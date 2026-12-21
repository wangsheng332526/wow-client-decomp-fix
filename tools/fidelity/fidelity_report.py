#!/usr/bin/env python3
"""Mede a fidelidade da decompilacao em relacao ao binario original.

Metricas (todas auditaveis a partir do proprio repositorio):
  1. Cobertura de funcoes por endereco: tags `// OFFSET: 0x...` unicas no
     codigo-fonte / total de funcoes do Wow.exe (decomp/decompile-index.json,
     gerado pelo Ghidra). Sem o indice, o total conhecido e usado como fallback.
  2. Tags totais (inclui duplicatas de inline/header) para nao esconder trabalho.

Uso:
    python tools/fidelity/fidelity_report.py            # texto
    python tools/fidelity/fidelity_report.py --json     # saida maquina
"""

import argparse
import json
import os
import re
import sys

# Listas de instanciacao de template: "// OFFSET: [0x401000<T>, 0x402000<U>, ...]"
# contam varias funcoes por linha; extrai todos os enderecos apos OFFSET:.
OFFSET_ALL_RE = re.compile(r"0x[0-9A-Fa-f]+")
# Total de procedimentos reconhecidos pelo Ghidra no Wow.exe 3.3.5a (12340)
# na ultima execucao registrada em decomp/decompile-index.json.
FALLBACK_TOTAL_FUNCTIONS = 28202
# Marcadores de lacuna comportamental (stub/TODO/nao implementado).
STUB_RE = re.compile(
    r"//\s*(TODO|FIXME|STUB|HACK|XXX|not implemented|unimplemented|placeholder)"
    r"|assert\s*\(\s*false\s*\)",
    re.IGNORECASE,
)


def scan_source(root: str):
    tags = 0
    addresses = set()
    per_dir = {}
    stubs = 0
    for dirpath, dirnames, filenames in os.walk(root):
        rel = os.path.relpath(dirpath, root).replace("\\", "/")
        if rel.startswith("ThirdParty") or "/Tests" in rel or rel.startswith("Tests"):
            continue
        for name in filenames:
            if not name.endswith((".cpp", ".h", ".hpp", ".c", ".s", ".nasm", ".asm", ".inc", ".inl")):
                continue
            path = os.path.join(dirpath, name)
            try:
                with open(path, "r", encoding="utf-8", errors="ignore") as fh:
                    for line in fh:
                        if STUB_RE.search(line):
                            stubs += 1
                        upper = line.upper()
                        if "OFFSET:" not in upper:
                            continue
                        tail = line[upper.index("OFFSET:") + len("OFFSET:"):]
                        found = OFFSET_ALL_RE.findall(tail)
                        for hexaddr in found:
                            tags += 1
                            addresses.add(int(hexaddr, 16))
                        key = rel.split("/")[0]
                        per_dir[key] = per_dir.get(key, 0) + len(found)
            except OSError:
                continue
    return tags, addresses, per_dir, stubs


def total_functions(repo_root: str) -> tuple:
    index = os.path.join(repo_root, "decomp", "decompile-index.json")
    if os.path.exists(index):
        try:
            with open(index, "r", encoding="utf-8") as fh:
                data = json.load(fh)
            selected = (data.get("latest_run") or {}).get("selected")
            if selected:
                return int(selected), "decomp/decompile-index.json"
        except (OSError, ValueError):
            pass
    return FALLBACK_TOTAL_FUNCTIONS, "fallback (ultima contagem Ghidra)"


def gap_breakdown(repo_root: str, ported) -> dict:
    """Classifica a lacuna usando os metadados do decompile-index.json.

    Separa o que nao deve ser portado (imports de DLL, thunks, CRT/lib
    nomeadas) do que sao FUN_ anonimas (candidatas a logica do cliente).
    """
    index = os.path.join(repo_root, "decomp", "decompile-index.json")
    out = {}
    if not os.path.exists(index):
        return out
    try:
        with open(index, "r", encoding="utf-8") as fh:
            data = json.load(fh)
    except (OSError, ValueError):
        return out
    for entry in data.get("functions") or []:
        addr = str(entry.get("address", ""))
        if not addr.startswith("0x") or int(addr, 16) in ported:
            continue
        name = entry.get("name") or ""
        if "::" in name:
            cat = "import_dll"
        elif name.lower().startswith("thunk"):
            cat = "thunk"
        elif not name.startswith("FUN_"):
            cat = "named_crt_lib"
        else:
            cat = "anonymous_candidate"
        out[cat] = out.get(cat, 0) + 1
    return out


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--json", action="store_true")
    parser.add_argument("--root", default=os.path.join(os.path.dirname(__file__), "..", ".."))
    args = parser.parse_args()

    repo = os.path.abspath(args.root)
    src_root = os.path.join(repo, "client")
    tags, addresses, per_dir, stubs = scan_source(src_root)
    total, total_source = total_functions(repo)
    coverage = 100.0 * len(addresses) / total if total else 0.0

    result = {
        "unique_functions_ported": len(addresses),
        "offset_tags_total": tags,
        "total_functions_original": total,
        "total_functions_source": total_source,
        "coverage_percent": round(coverage, 2),
        "gap_functions": total - len(addresses),
        "gap_breakdown": gap_breakdown(repo, addresses),
        "behavioral_gap_markers": stubs,
        "tags_per_top_dir": dict(sorted(per_dir.items(), key=lambda kv: -kv[1])[:8]),
    }

    if args.json:
        print(json.dumps(result, indent=2))
    else:
        print("Fidelidade da decompilacao (funcoes por endereco)")
        print("=" * 52)
        print(f"Funcoes portadas (enderecos unicos) : {len(addresses):>6}")
        print(f"Tags OFFSET totais (com inline/dup) : {tags:>6}")
        print(f"Funcoes no Wow.exe original        : {total:>6}  [{total_source}]")
        print(f"Cobertura                         : {coverage:5.2f}%")
        print(f"Funcoes faltando                  : {total - len(addresses):>6}")
        print(f"Marcadores de lacuna (stub/TODO)  : {stubs:>6}")
        if result["gap_breakdown"]:
            print("Lacuna por categoria (decompile-index):")
            for k, v in sorted(result["gap_breakdown"].items(), key=lambda kv: -kv[1]):
                print(f"  {k:<24} {v:>6}")
        print("Tags por diretorio de topo:")
        for k, v in result["tags_per_top_dir"].items():
            print(f"  {k:<24} {v:>6}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
