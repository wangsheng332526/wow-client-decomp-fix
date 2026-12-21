# Fidelidade comportamental - "o servidor nao percebe a diferenca"

Objetivo do projeto: se o cliente fosse conectado a um servidor oficial, o
servidor nao deveria conseguir distinguir nosso build do Wow.exe 3.3.5a (12340).

## O que um servidor observa de um cliente

| Criterio | Como o servidor percebe | Status atual |
|---|---|---|
| Versao/build | `CMSG_AUTH_SESSION` envia build 12340 | OK - `GAME_BUILD 12340` em `GameVersion.h`, usado em `BattlenetLogin.cpp` |
| Plataforma | fourcc `"Win"` no auth | OK - `BSN::FourCC("Win")` |
| Arquitetura (x86/x64) | nao e enviada no protocolo | irrelevante para o servidor |
| Opcodes/respostas | todo `SMSG_*` esperado deve ter reacao equivalente | depende das funcoes portadas (74,64% hoje) |
| Warden (anti-cheat) | `SMSG_WARDEN_DATA` deve ser processado/respondido | estrutura portada (`WardenClient.cpp`, OFFSETs identicos) |
| Assinaturas de dados | MD5 de MPQs e `.toc.sig` | verificacoes ATIVAS por padrao (`WOWDECOMP_DISABLE_SIGNATURE_CHECKS` OFF) |
| AddOns | checksums enviados no auth | portado |
| Timing/throughput | comportamento anormal (stalls, repeticao) | a medir em jogo |

## Metricas auditaveis (tools/fidelity/fidelity_report.py)

```
Funcoes portadas (enderecos unicos) :  24788
Tags OFFSET totais (com inline/dup) :  26104
Funcoes no Wow.exe original        :  28202  [decomp/decompile-index.json]
Cobertura                         : 87.89%
Funcoes faltando                  :   3414
Marcadores de lacuna (stub/TODO)  :      4  (todos no SDK FMOD vendored)
```

Leitura:
- 87,89% e a proxy principal: funcao nao portada = comportamento ausente.
- 3.414 funcoes faltando; parte delas e STL/CRT gerada pelo compilador
  (ex.: ctors de std::string em cache), que nao deve ser portada.
- Nao ha stub/TODO marcado no codigo decompilado proprio.
- Pseudo-codigo das funcoes restantes esta em cache local em decomp/functions/
  (27.732 arquivos nomeados por endereco), permitindo port sem Ghidra ao vivo.

## O que NAO se pode prometer

- Igualdade byte-a-byte do executavel: o original e x86/MSVC2005, nosso build e
  x64/MSVC2022. O servidor nao ve bytes, ve comportamento - entao isso nao
  bloqueia o objetivo.
- 99,999% "de bytes" e impossivel; 99,999% de cobertura/comportamento e
  atingivel quando todas as funcoes forem portadas e verificadas.

## Plano para fechar a lacuna

1. Portar as 7.152 funcoes restantes (por modulo; ver o relatorio por diretorio).
2. Para cada funcao portada, comparar com o binario original (build Win32 no
   mesmo endereco) e classificar: identica / equivalente / diferente.
3. Aumentar os testes (hoje 327) por funcao portada.
4. Quando o `Wow.exe`/`Wow.pdb` originais estiverem no workspace, automatizar a
   comparacao de layouts de struct.
