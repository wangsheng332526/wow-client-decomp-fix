# World of Warcraft 3.3.5a (build 12340) — Estudo do Cliente

> Objetivo: documentação completa do cliente para reimplementação de um cliente
> compatível, rodando em servidor privado.

## Identidade do alvo

| Campo | Valor |
|---|---|
| Produto | World of Warcraft Retail 3.3.5a |
| Versão | 3, 3, 5, 12340 |
| Executável | `C:\games\wow335a\Wow.exe` |
| Tamanho | 7.704.216 bytes (7,35 MB) |
| SHA-256 | `aa63a5750d60ef16746c686b3d5e26876d98953eab08b1c026cd0faf78e88cb8` |
| Formato | PE32, x86 (32 bits), little-endian |
| Compilador | MSVC 8 (importa msvcr80.dll) |
| ImageBase | `0x00400000` |
| EntryPoint | RVA `0x1000` (`0x00401000`) |
| DynamicBase | desabilitado (sem ASLR) |
| DEP/NX | habilitado |
| Authenticode | presente (assinatura digital Blizzard) |

## Inventário da instalação

```
C:\games\wow335a\
  Wow.exe              7,35 MB   cliente principal
  WowError.exe         0,33 MB   crash reporter
  Repair.exe           0,93 MB   reparador de instalação
  Battle.net.dll      14,87 MB   biblioteca Battle.net
  dbghelp.dll          0,99 MB
  DivxDecoder.dll      0,39 MB
  ijl15.dll            0,36 MB   Intel JPEG Library
  Scan.dll             0,05 MB
  unicows.dll          0,23 MB   Unicode layer Win9x
  msvcr80.dll          0,60 MB   (na instalação C:\games\Wrath of the Lich King)
  Data\                 MPQs completos (~16 GB) desde a conclusão dos downloads
  Data\enUS\            MPQs de locale completos (interface, falas, patches)
```

### Estado dos arquivos de dados
- Atualizado em 2026-12-16: os MPQs de `C:\games\wow335a\Data` (raiz e
  `enUS`) estão **completos** e começam com `MPQ\x1A`.
- Há uma segunda instalação em `C:\games\Wrath of the Lich King\Data` com
  MPQs base válidos, porém de outra cópia. **Não misturar** os dois conjuntos:
  a combinação de base de uma instalação com locale da outra causa crash
  (ver `02-client-bases.md`).
- Com os dados completos, a análise de formatos (M2, ADT, WMO, DBC, BLP…)
  pode prosseguir.

## Metodologia

1. Inventário estático (PE, imports, recursos, strings).
2. Análise de código com REA/Ghidra: funções, xrefs, pseudocódigo.
3. Documentação por subsistema em `docs/`, cada afirmação ancorada em
   endereço de função/string do binário.

## Documentos

- `01-pe-layout.md` — seções, imports, diretórios do PE
- `_strings_all.txt` — 25.773 strings ASCII extraídas do binário (>= 5 chars)
