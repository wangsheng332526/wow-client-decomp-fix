#!/usr/bin/env python3
"""Banco de simbolos persistente do wow-client-decomp (symbols/wow.dbd).

O banco e JSON Lines: um objeto por linha, endereco original como chave.
Consulte ANTES de analisar; registre TODA funcao examinada.

Uso:
    py symbols/dbd.py lookup 0x792300
    py symbols/dbd.py record '{"addr":"0x792300","name":"...","status":"ported",...}'
    py symbols/dbd.py record -                # le o JSON do stdin
    py symbols/dbd.py record --file entry.json
    py symbols/dbd.py stats
    py symbols/dbd.py check                  # compara com as tags OFFSET do fonte
"""

import argparse
import json
import os
import re
import sys

DB_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "wow.dbd")
REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CLIENT_ROOT = os.path.join(REPO_ROOT, "client")

ADDR_RE = re.compile(r"^0x[0-9a-fA-F]+$")
STATUSES = (
    "ported",
    "duplicate",
    "crt_stl",
    "crt_static_init",
    "thunk",
    "blocked",
    "needs_review",
)
REQUIRED = ("addr", "name", "status", "evidence", "session")
OPTIONAL_STR = ("class", "file", "kind", "struct")
OPTIONAL_OTHER = ("fields", "calls")


def canonical_addr(addr):
    if not isinstance(addr, str) or not ADDR_RE.match(addr):
        raise ValueError(f"addr invalido: {addr!r} (esperado 0xHEX)")
    return f"0x{int(addr, 16):X}"


def load_entries(path=DB_PATH):
    entries = []
    if not os.path.exists(path):
        return entries
    with open(path, "r", encoding="utf-8") as fh:
        for lineno, line in enumerate(fh, 1):
            line = line.strip()
            if not line:
                continue
            try:
                entries.append(json.loads(line))
            except ValueError as exc:
                raise ValueError(f"{path}:{lineno}: JSON invalido: {exc}")
    return entries


def index_by_addr(entries):
    out = {}
    for entry in entries:
        try:
            out[canonical_addr(entry.get("addr"))] = entry
        except ValueError:
            continue
    return out


def validate(entry):
    if not isinstance(entry, dict):
        raise ValueError("a entrada precisa ser um objeto JSON")
    for key in REQUIRED:
        if key not in entry:
            raise ValueError(f"campo obrigatorio ausente: {key}")
    entry["addr"] = canonical_addr(entry["addr"])
    if entry["status"] not in STATUSES:
        raise ValueError(f"status invalido: {entry['status']!r} (use {', '.join(STATUSES)})")
    for key in REQUIRED[1:]:
        if not isinstance(entry[key], str) or not entry[key]:
            raise ValueError(f"{key} deve ser string nao vazia")
    for key in OPTIONAL_STR:
        if key in entry and entry[key] is not None and not isinstance(entry[key], str):
            raise ValueError(f"{key} deve ser string")
    if "fields" in entry:
        if not isinstance(entry["fields"], dict):
            raise ValueError("fields deve ser objeto {offset: nome}")
        for key, value in entry["fields"].items():
            if not isinstance(key, str) or not isinstance(value, str):
                raise ValueError("fields exige chaves e valores string")
    if "calls" in entry:
        if not isinstance(entry["calls"], list):
            raise ValueError("calls deve ser lista")
        entry["calls"] = [canonical_addr(call) for call in entry["calls"]]
    return entry


def cmd_lookup(args):
    found = index_by_addr(load_entries()).get(canonical_addr(args.addr))
    if not found:
        print(f"nao encontrado: {canonical_addr(args.addr)}")
        return 1
    print(json.dumps(found, indent=2, ensure_ascii=False))
    return 0


def read_record_json(args):
    if args.file:
        with open(args.file, "r", encoding="utf-8") as fh:
            return fh.read()
    if args.json == "-":
        return sys.stdin.read()
    if args.json:
        return args.json
    return sys.stdin.read()


def cmd_record(args):
    try:
        entry = validate(json.loads(read_record_json(args)))
    except ValueError as exc:
        print(f"erro: {exc}", file=sys.stderr)
        return 2
    entries = load_entries()
    existing = index_by_addr(entries).get(entry["addr"])
    if existing and not args.replace:
        print(f"erro: {entry['addr']} ja registrado: {existing.get('name')} ({existing.get('status')})",
              file=sys.stderr)
        return 1
    if existing:
        entries = [entry if item.get("addr") and canonical_addr(item["addr"]) == entry["addr"] else item
                   for item in entries]
    else:
        entries.append(entry)
    tmp = DB_PATH + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="\n") as fh:
        for item in entries:
            fh.write(json.dumps(item, ensure_ascii=False, separators=(",", ":")) + "\n")
    os.replace(tmp, DB_PATH)
    print(f"registrado: {entry['addr']} {entry['name']} [{entry['status']}]")
    return 0


def cmd_stats(_args):
    entries = load_entries()
    counts = {}
    for entry in entries:
        counts[entry.get("status", "?")] = counts.get(entry.get("status", "?"), 0) + 1
    print(f"entradas: {len(entries)}")
    for status in STATUSES:
        if status in counts:
            print(f"  {status:<16} {counts[status]:>6}")
    return 0


SOURCE_EXTS = (".cpp", ".h", ".hpp", ".c", ".s", ".nasm", ".asm", ".inc", ".inl")
ADDR_TOKEN_RE = re.compile(r"0x[0-9A-Fa-f]+")
QUALIFIED_RE = re.compile(r"((?:[A-Za-z_]\w*(?:<[^>]*>)?::)+[~A-Za-z_]\w*(?:<[^>]*>)?)")


def _infer_name(lines, start):
    """Nome da funcao a partir da assinatura que segue a tag OFFSET."""
    for line in lines[start + 1:start + 10]:
        text = line.strip()
        if not text or text.startswith(("//", "#", "/*", "*")):
            continue
        if text.startswith("template"):
            continue
        if "(" not in text:
            continue
        signature = text.split("(", 1)[0].strip()
        if "operator" in signature:
            return signature[signature.index("operator"):]
        qualified = QUALIFIED_RE.search(signature)
        if qualified:
            return qualified.group(1)
        return signature.rsplit(" ", 1)[-1]
    return None


def source_tags():
    """Mapa endereco -> (arquivo, nome) das tags OFFSET do fonte."""
    tags = {}
    for dirpath, _dirnames, filenames in os.walk(CLIENT_ROOT):
        rel = os.path.relpath(dirpath, CLIENT_ROOT).replace("\\", "/")
        if rel.startswith("ThirdParty") or rel.startswith("Tests") or "/Tests" in rel:
            continue
        for name in filenames:
            if not name.endswith(SOURCE_EXTS):
                continue
            path = os.path.join(dirpath, name)
            relpath = os.path.relpath(path, REPO_ROOT).replace("\\", "/")
            with open(path, "r", encoding="utf-8", errors="ignore") as fh:
                lines = fh.readlines()
            for lineno, line in enumerate(lines):
                upper = line.upper()
                if "OFFSET:" not in upper:
                    continue
                tail = line[upper.index("OFFSET:") + len("OFFSET:"):]
                addresses = [f"0x{int(hexaddr, 16):X}" for hexaddr in ADDR_TOKEN_RE.findall(tail)]
                if not addresses:
                    continue
                inferred = _infer_name(lines, lineno)
                for addr in addresses:
                    if addr not in tags:
                        tags[addr] = (relpath, inferred or f"sub_{addr[2:]}")
    return tags


def cmd_check(_args):
    entries = index_by_addr(load_entries())
    tags = source_tags()
    missing = sorted(set(tags) - set(entries), key=lambda a: int(a, 16))
    print(f"tags OFFSET no fonte: {len(tags)}")
    print(f"enderecos no banco   : {len(entries)}")
    print(f"tags sem entrada    : {len(missing)}")
    for addr in missing[:20]:
        print(f"  {addr}")
    if len(missing) > 20:
        print(f"  ... e mais {len(missing) - 20}")
    return 0 if not missing else 1


def cmd_backfill(_args):
    entries = load_entries()
    known = index_by_addr(entries)
    tags = source_tags()
    added = 0
    for addr in sorted(set(tags) - set(known), key=lambda a: int(a, 16)):
        file, name = tags[addr]
        entry = {
            "addr": addr,
            "name": name,
            "class": name.rsplit("::", 1)[0] if "::" in name else "",
            "file": file,
            "status": "ported",
            "kind": "backfill",
            "evidence": "backfill: tag OFFSET ja existente no fonte (nome inferido da assinatura seguinte)",
            "session": "2026-12-21",
        }
        entries.append(validate(entry))
        known[addr] = entry
        added += 1
    tmp = DB_PATH + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="\n") as fh:
        for item in entries:
            fh.write(json.dumps(item, ensure_ascii=False, separators=(",", ":")) + "\n")
    os.replace(tmp, DB_PATH)
    print(f"backfill: {added} entradas adicionadas, {len(entries)} no total")
    return 0


def main():
    parser = argparse.ArgumentParser(description="Banco de simbolos wow.dbd")
    sub = parser.add_subparsers(dest="command", required=True)

    lookup = sub.add_parser("lookup", help="consulta um endereco")
    lookup.add_argument("addr")
    lookup.set_defaults(func=cmd_lookup)

    record = sub.add_parser("record", help="valida e registra uma entrada JSON")
    record.add_argument("json", nargs="?", help="objeto JSON, ou - para stdin")
    record.add_argument("--file", help="le o objeto JSON deste arquivo")
    record.add_argument("--replace", action="store_true", help="substitui a entrada do mesmo endereco")
    record.set_defaults(func=cmd_record)

    stats = sub.add_parser("stats", help="contagem por status")
    stats.set_defaults(func=cmd_stats)

    check = sub.add_parser("check", help="compara o banco com as tags OFFSET do fonte")
    check.set_defaults(func=cmd_check)

    backfill = sub.add_parser("backfill", help="registra as tags OFFSET existentes ainda ausentes")
    backfill.set_defaults(func=cmd_backfill)

    args = parser.parse_args()
    return args.func(args)


if __name__ == "__main__":
    sys.exit(main())
