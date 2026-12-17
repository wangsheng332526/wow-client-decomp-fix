# Roadmap de melhorias do cliente

> Plano apenas: nada aqui foi implementado. Referência de "cliente mais
> recente": fork Esteria (`STRHercules/wowdecomp`, branch `Esteria`), além do
> runtime de mods do WarcraftXL. Base atual: upstream `wowdecomp`
> (`refs/wow-3.3.5-decomp`), x64 compilando, rodando e logando em `10.1.2.16`.

## Princípios

1. **Fidelidade primeiro.** Toda mudança que altera lógica decompilada deve ser
   comparada com o `Wow.exe` original (REA) e documentada com o `// OFFSET:`.
2. **Stock por padrão.** O cliente deve continuar funcionando em servidor
   3.3.5a comum. Features que exigem servidor custom ficam atrás de opção de
   build (ex.: `WOWDECOMP_EXTENDED_LIMITS`).
3. **Isolamento.** Preferir o sistema de extensões/flags a espalhar `#ifdef`s
   pelo núcleo.
4. **Licença consciente.** A árvore Esteria não tem licença; o Lumenveil é
   GPL-2.0; dados Retail não são distribuíveis. Nada de terceiros entra sem
   decisão explícita.
5. **Nada entra sem validação**: build x64 Release, smoke test de 20 s, login
   em `10.1.2.16` (TCP 3724/8085) e documentação.

## Fontes de melhorias

| Fonte | O que oferece | Uso no plano |
|---|---|---|
| Fork Esteria (mais recente) | +283 mil linhas, 18 extensões, Vulkan/D3D11, HD, housing, raças Retail, limites estendidos, correções | catálogo principal |
| WarcraftXL | runtime de mods (seams), Vulkan, ABI de mods | trilha opcional |
| `Wow.exe` original via REA | verdade sobre comportamento | validação de tudo |
| Nossa própria doc (`00`–`03`) | PE, bases, conexão | rastreabilidade |

Módulos que só existem no Esteria: `Engine/Source/Lumenveil`,
`Engine/Source/Retail`, `Engine/Source/UnitOutline`, `WoW/Source/Extension`,
`Gx/CGxDeviceVulkan`, `Gx/CGxDeviceD3d11`, `WorldClient/HD`, `Extensions/*`.

## Trilha A — Infraestrutura e reprodutibilidade (fazer primeiro)

| ID | Item | Origem | Esforço | Risco | Dependência |
|---|---|---|---|---|---|
| A1 | Repositório git próprio para o cliente novo (hoje `refs/` são clones soltos) | nossa | P | baixo | — |
| A2 | Script único de build (`build.ps1`) para x64 Release, threads e smoke test | nossa | P | baixo | A1 |
| A3 | Fixar toolchain: VS 2022, CMake **3.31** para third-party antigo (o zlib-ng do Esteria falhou no CMake 4.4), Python 3.12 | nossa/Esteria | P | baixo | A1 |
| A4 | Preservar/espelhar o upstream descontinuado e o snapshot local (o repositório original foi esvaziado) | contexto | P | baixo | A1 |
| A5 | Documentar contrato do servidor `10.1.2.16` (stock ou custom?) | nossa | P | baixo | usuário |
| A6 | Baseline de testes: hash do exe, tempo de build, smoke, login | nossa | P | baixo | A2 |

## Trilha B — Correções de estabilidade (baixo risco, alto valor)

Itens listados no README do Esteria ("Stability and fixes") e verificáveis no
binário original:

| ID | Item | Esforço | Risco | Validação |
|---|---|---|---|---|
| B1 | Packets de guild bank | M | baixo | REA + login + abrir banco de guilda |
| B2 | `IsTransport` em units | P | baixo | REA + teste em barco/zeppelin |
| B3 | Tipos de retorno Lua de `UnitAttackPower` | P | baixo | REA + `/dump UnitAttackPower` |
| B4 | Correções de console | P | baixo | REA + comandos |
| B5 | Linhas longas de CVar não truncarem `Config.wtf` | P | baixo | teste de escrita/leitura |
| B6 | Sombras de árvore não girarem com a câmera | M | médio | comparação visual + REA |
| B7 | Limite de upload de textura no Vulkan (só após F1) | P | baixo | depende da trilha F |

## Trilha C — Sistema de extensões (habilitador)

| ID | Item | Origem | Esforço | Risco |
|---|---|---|---|---|
| C1 | Portar `WoW/Source/Extension` (carregador, manager, hooks de script) | Esteria | G | médio |
| C2 | Portar `Extensions/HelloWorld` como prova de conceito | Esteria | P | baixo |
| C3 | Documentar a API de extensão e o formato de build | nossa | P | baixo |
| C4 | Só então portar extensões de valor (ver trilha D) | Esteria | G | médio |

## Trilha D — Interface e QoL (maioria client-only)

| ID | Item | Origem | Esforço | Risco | Precisa de servidor? |
|---|---|---|---|---|---|
| D1 | Seletor nativo de cursor | Esteria | M | baixo | não |
| D2 | Overlay de performance (FPS, draw calls, CPU) | Esteria | P | baixo | não |
| D3 | Páginas extras de vídeo (view distance, horizonte, fog, FOV) | Esteria | M | baixo | não |
| D4 | Loot beams | Esteria | M | baixo | não |
| D5 | Unit outlines | Esteria | G | médio | não |
| D6 | Rádio Everlook (player FMOD) | Esteria | M | baixo | não |
| D7 | DigitalInventory | Esteria | G | médio | sim (índice no servidor) |
| D8 | Character hot-swap | Esteria | GG | alto | sim |
| D9 | Transmog | Esteria | G | médio | provavelmente sim |

## Trilha E — Limites estendidos (opt-in)

Fundamentação já pronta em `refs/wowdecomp/docs/uncaps.md`.

| ID | Item | Esforço | Risco | Observação |
|---|---|---|---|---|
| E1 | Quest log 1000 / containers 254 / classes 254 | GG | alto | muda layout de campos do player; exige servidor com os mesmos offsets |
| E2 | Gerar `limits.json` e contrato com o servidor | M | médio | Python 3.10+ no configure |
| E3 | UI de quest log estendida (addon EsteriaQuestLog) | G | médio | depende de E1 |

Só faz sentido se o servidor `10.1.2.16` for adaptado; em servidor stock use
os valores padrão (25/36).

## Trilha F — Renderização (alto esforço, alto risco)

| ID | Item | Origem | Esforço | Risco | Pré-requisito |
|---|---|---|---|---|---|
| F1 | Backend Vulkan (`CGxDeviceVulkan`) | Esteria | GG | alto | C++20 |
| F2 | Backend D3D11 (`CGxDeviceD3d11`) | Esteria | GG | alto | — |
| F3 | Lumenveil (GPL-2.0) | Esteria | G | médio | F1 |
| F4 | Efeitos HD "Azeroth Remastered" | Esteria | GG | alto | F1 + tradução de shaders |
| F5 | Living Azeroth (vento, grama, neve) | Esteria | GG | alto | F1 + tabelas `.cdbc` |
| F6 | Ferramentas de tradução offline de shaders | Esteria | G | médio | F1 |

O próprio README do Esteria diz que o Vulkan é WIP: compilar não prova
renderização correta. Sempre comparar com o D3D9 original.

## Trilha G — Conteúdo Retail e raças

| ID | Item | Esforço | Risco | Observação |
|---|---|---|---|---|
| G1 | CASC/CDN local + cache | GG | alto | exige instalação Retail do usuário |
| G2 | Adaptador de modelos M2 Retail | GG | alto | depende de G1 |
| G3 | WMO/terreno Retail reescritos para 3.3.5a | GG | alto | depende de G1 |
| G4 | Raças/customização Retail | GG | alto | depende de G1–G3 + servidor |
| G5 | Housing | GG | alto | fortemente acoplado ao servidor Esteria |
| G6 | Modelos M3 (ASECM3) | G | médio | exige metadados gerados por Python |

Nada desta trilha é necessário para "cliente idêntico ao 3.3.5a": ela vai
além do original.

## Trilha H — Modding (WarcraftXL)

| ID | Item | Esforço | Risco |
|---|---|---|---|
| H1 | Integrar runtime de mods/seams | GG | alto |
| H2 | Portar ABI/SDK de mods | G | médio |

Conflita com a meta de fidelidade; manter como fork/branch separado.

## Priorização recomendada

1. **Fase 0 (agora):** trilha A (infra, repo, script, toolchain, baseline).
2. **Fase 1:** trilha B (correções) + validação REA de cada uma.
3. **Fase 2:** trilha C (extensões) e depois D1–D4, D6 (QoL client-only).
4. **Fase 3:** D5, D7–D9 conforme servidor.
5. **Fase 4:** trilha E se o servidor for customizado.
6. **Backlog:** trilhas F, G e H — só com decisão explícita, pois são projetos
   de meses e trazem riscos de licença e de manutenção.

## Critérios de aceite (para qualquer item)

- Build x64 Release sem erros; Win32 de layout sem regressão.
- Smoke test: 20 s sem crash, janela respondendo, sem `Errors/`.
- Login em `10.1.2.16`: conexões `Established` em 3724 e 8085.
- Se tocar código decompilado: comparação REA com `Wow.exe`, com evidência.
- Documentação atualizada em `docs/`.

## Riscos e questões abertas

- **Licença/legal:** upstream recebeu cease-and-desist e foi esvaziado. O nosso
  uso é local/privado, mas não há garantia jurídica; decisão do usuário.
- **Servidor:** `10.1.2.16` é stock (Trinity/Azeroth) ou Esteria? Isso decide
  quais features de servidor fazem sentido.
- **Dados Retail:** só com instalação Retail disponível.
- **CMake 4.4** quebra third-party do Esteria; usar CMake 3.31 nos testes daquele fork.
- **Vulkan** é WIP no próprio Esteria.
