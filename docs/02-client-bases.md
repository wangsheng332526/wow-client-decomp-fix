# Bases de código disponíveis (decompilações do cliente 3.3.5a)

> Objetivo: escolher a base para reimplementação do cliente. Data da análise: 2026-12-16.
> Nada foi compilado nesta máquina: não há MSVC nem CMake instalados, então a
> avaliação de build vem do `CMakeLists.txt` e da documentação de cada projeto.

## Metodologia

- Clones rasos (`--depth 1`) em `refs/`: `warcraftxl-client`, `wowdecomp`,
  `wow-3.3.5-decomp` e `wowdecomp-upstream` (SatyPardus, usado como referência).
- Contagem de arquivos, linhas, tags `// OFFSET:` (funções portadas) e marcadores
  `TODO/FIXME/STUB`.
- Leitura de README, `UPSTREAM.md`, `NOTICE.md` e `CMakeLists.txt` de cada árvore.
- Metadados do GitHub (último commit, estrelas, forks, atividade).

## Linhagem

> Atualização 2026-12-17: o repositório upstream `SatyPardus/wowdecomp` foi
> esvaziado e descontinuado (README: "cease and decist... the decompilation
> projects are discontinued"). O snapshot local em `refs/wow-3.3.5-decomp` é
> agora uma das cópias preservadas; os forks Esteria e WarcraftXL são a
> linhagem viva.

Os quatro repositórios são a mesma decompilação: `SatyPardus/wowdecomp`,
depois forkada e estendida. O histórico do upstream foi recriado/squashado em
2026-10-29, então os forks guardam parte da linhagem antiga.

| Repositório | HEAD analisado | Data | Papel |
|---|---|---|---|
| `bloodfangx/wow-3.3.5-decomp` | `20f9120` | 2026-10-23 | snapshot limpo do upstream |
| `WarcraftXL-Labs/client` | `fdb9ad1` | 2026-10-30 | upstream + runtime de mods WarcraftXL |
| `STRHercules/wowdecomp` | `4c1ca4d` (branch `Esteria`) | 2026-12-16 | fork Esteria, muito estendido e ativo |
| `SatyPardus/wowdecomp` (upstream) | `01fe5bf` | 2026-10-29 | referência canônica da decompilação |

## Métricas do código-fonte

| Base | Arquivos .cpp/.h | Linhas | Tags `OFFSET` | Marcadores TODO/STUB | Tamanho do clone |
|---|---:|---:|---:|---:|---:|
| wow-3.3.5-decomp | 2.805 | 788.445 | 21.728 | 1.330 | 59,7 MB |
| warcraftxl-client | 2.820 | 794.323 | 21.729 | 1.330 | 60,0 MB |
| STRHercules (Esteria) | 3.957 | 1.071.345 | 21.726 | 1.504 | 589,2 MB |

O núcleo portado é o mesmo em todas (~21,7 mil funções com endereço de
origem). O README do upstream declara **24.515 de 27.157 funções (90,3%)** e
**93,2% dos bytes de código** cobertos em 2026-10-15. Portanto "completude da
decompilação" não diferencia as bases; o que diferencia é o que cada fork
adiciona por cima.

## Perfil de cada base

### 1. `bloodfangx/wow-3.3.5-decomp` — upstream puro (recomendado para fidelidade)

- Snapshot exato do `SatyPardus/wowdecomp` em `20f9120` (2026-10-23), sem
  modificações de fork.
- Alvo principal x64; Win32 continua compilando e serve para conferir layouts
  de struct contra o Wow.exe 32 bits (precisa de NASM e do `DivxDecoder.dll`).
- Opções mínimas: `WOWDECOMP_DISABLE_SIGNATURE_CHECKS` e
  `WOWCLIENT_CRASH_LOG`. Sem dependências externas além do Visual Studio 2022,
  CMake e os dados originais do cliente.
- Prós: árvore limpa, focada em reproduzir o binário original; melhor ponto de
  partida para um cliente "idêntico".
- Contras: repositório parado em outubro/2026; upstream com pouca atividade
  (4 estrelas) e descrição "Big ol' cease and decist", ou seja, risco de sumir.
  Manter espelho local.

### 2. `WarcraftXL-Labs/client` — upstream + runtime de mods

- Fork do upstream em `d36a92c` (2026-10-17), com merge do upstream até
  `20f9120` (2026-10-23) e adições próprias: runtime `WarcraftXL.dll`, seams,
  renderer Vulkan (`CGxDeviceVk`), SDK de mods.
- x64 é o alvo; o próprio README diz que o Win32 **não linka** neste ponto
  (8 símbolos não resolvidos).
- Para compilar exige checkouts de `WarcraftXL/core` e `WarcraftXL/sdk` ao lado.
- Prós: arquitetura de mods pronta, Vulkan, documentação de integração.
- Contras: não é um cliente "stock"; depende de mais dois repositórios;
  plataforma de modding, não base de fidelidade.

### 3. `STRHercules/wowdecomp` (Esteria) — mais completo em funcionalidades

- Fork privado da Esteria, branch `Esteria`, commit de hoje (2026-12-16),
  52 estrelas e 234 forks: é a árvore mais usada e mais ativa.
- Vai muito além do upstream: Vulkan (Lumenveil, Azeroth Remastered), housing,
  raças Retail e customizadas, extensões (Housing, DigitalInventory,
  CharacterSwap, Skate...), correções de estabilidade, documentação extensa.
- Mantém a arquitetura de extensões: boa parte das features fica fora do núcleo.
- Prós: a mais completa e a mais testada em servidor real; ótima mina de
  correções e documentação.
- Contras: 589 MB de árvore (docs, assets, snapshots em `state/`,
  `GarrisonHandoff/`); fortemente acoplada ao servidor Esteria (opcodes e
  recursos próprios); mistura código GPL-2 (Lumenveil) com código sem licença;
  mais superfície de bugs por ser experimental em várias frentes.

## Comparativo resumido

| Critério | wow-3.3.5-decomp | WarcraftXL | Esteria |
|---|---|---|---|
| Fidelidade ao original | **melhor** | média | média |
| Funcionalidades extras | nenhuma | mods + Vulkan | **muitas** |
| Build x64 documentado | sim | sim | sim |
| Build Win32 | sim | **não linka** | sim |
| Dependências externas | nenhuma | core + sdk | opcionais/extensões |
| Atividade | parada (out/2026) | out/2026 | **diária** |
| Adequação a servidor privado stock | **alta** | baixa | média (é Esteria) |

## Recomendação

1. **Base principal para um cliente fiel ao 3.3.5a: o upstream**
   (`bloodfangx/wow-3.3.5-decomp`, equivalente ao `SatyPardus/wowdecomp`).
   É a árvore limpa, sem dependências externas e com a maior aderência ao
   binário original.
2. **Usar a Esteria como referência/laboratório**, não como base: cherry-pick de
   correções, extensões e documentação, sempre comparando com as endereços
   `// OFFSET:` do núcleo.
3. **WarcraftXL só entra se o objetivo for modding**; não serve como base de um
   cliente idêntico ao original.
4. Nenhuma das bases dispensa o reverse do `Wow.exe` para fechar os ~10% de
   funções ausentes e validar comportamento. Com o binário em mãos, o fluxo REA
   continua a partir de `docs/00-overview.md`.

## Teste de build (2026-12-16)

Toolchain instalado nesta máquina (sem privilégios de administrador):

- Visual Studio 2022 Build Tools 17.14 + workload `VCTools` (MSVC 19.44.35230)
- Windows SDK 10.0.26100
- CMake 4.4.4 e Ninja 1.13.2 (winget, escopo do usuário)
- NASM 2.16.03 portátil (só necessário para o build Win32)

Resultado do `wow-3.3.5-decomp` (upstream puro):

```
cmake -S refs/wow-3.3.5-decomp -B build/wow335-x64 -G "Visual Studio 17 2022" -A x64
cmake --build build/wow335-x64 --config Release --target WowClient --parallel
```

- Configuração e compilação **concluídas com sucesso** (x64, Release).
- Apenas warnings (C4244, C4267, C4309/C4369, C4018...), nenhum erro.
- Artefato: `refs/wow-3.3.5-decomp/bin/Win/WowClient64.exe`, 9.866.752 bytes,
  PE32+ x64, subsistema Windows GUI, ImageBase `0x140000000`,
  EntryPoint `0x140022EB0`.

Tentativa de build do fork Esteria (2026-12-17, mesma toolchain):

- `cmake -S refs/wowdecomp -B build/esteria-x64 -G "Visual Studio 17 2022" -A x64`
  falha na extensão ASECM3: "M3 semantic metadata is stale; run
  Modules/ASECM3/tools/generate_semantics.py" (exige Python).
- Com `-DWOWDECOMP_ENABLE_ASEC_M3=OFF`, falha em `ThirdParty/zlib-ng`:
  `add_library` sem fontes (CMake 4.4). Não é evidência de que o fork não
  compila no ambiente dos mantenedores, mas mostra que ele não compila "out of
  the box" num clone limpo como o upstream.

Win32 (opcional, usado para conferir layouts contra o binário original):

```
cmake -S refs/wow-3.3.5-decomp -B build/wow335-win32 -G "Visual Studio 17 2022" -A Win32 -DNASM_EXECUTABLE=<nasm.exe>
cmake --build build/wow335-win32 --config Release --target WowClient --parallel
```

- Configuração e compilação do código: OK (NASM e `DivxDecoder.dll` usados).
- Sem alterações, o **link falha** com 8 símbolos não resolvidos (`LNK1120`):
  `GatherAdditionalChecks`, `InitTokenSeed`,
  `CGlueMgr::PatchDownloadExecuteCommand`, `AdditionalCheck1`,
  `BattlenetApplication::Resolve`, `Packet_SMSG_CHECK_FOR_BOTS`,
  `LoadEncryptedModule`, `Battlenet::Library::Load`. As implementações estão
  só em `WoW/Source/Win64/` e `WoW/Source/Glue/Win64/`. O README do
  upstream/Esteria afirma que Win32 compila; o README do WarcraftXL já
  documenta a limitação.
- Com stubs locais em `WoW/Source/Win32/Win32Stubs.cpp` (inertes, não
  versionados) o link fecha: `WowClient32.exe`, 8.028.672 bytes, PE32 x86,
  ImageBase `0x400000`, EntryPoint `0x41F0F0`.
- O executável Win32 inicia mas não cria janela em 30 s (2 threads, ~6 MB,
  sem logs). Win32 serve para conferência de layouts, não para rodar o jogo.

### Smoke test em jogo

Dados montados por hardlink em `build/smoke-official` (16,1 GB, sem cópia):
MPQs base de `C:\games\wow335a\Data` + MPQs de locale de
`C:\games\wow335a\Data\enUS`. Todos os MPQs têm magic `MPQ\x1A` válido.

- O cliente x64 inicia em D3D9 (AMD RX 6650 XT), inicializa Gx e som, cria a
  janela e permanece rodando e respondendo: título `Waystone`, working set
  ~227 MB, sem pasta `Errors` e sem crash. Encerrado manualmente após o teste.
- `Logs/cpu.log`, `Logs/gx.log` e `Logs/SESound.log` são gerados normalmente.
- Controle com o `Wow.exe` original e o mesmo Data: janela
  `World of Warcraft`, respondendo, ~220 MB, sem `Errors`. Confirma que o
  conjunto de dados está completo.
- Login validado contra o servidor privado `10.1.2.16`: conexões TCP
  `Established` nas portas 3724 (auth) e 8085 (world) — ver
  `03-connecting.md`. Entrada no mundo ainda não foi validada.

Tentativa anterior (registro): misturar os MPQs base de
`C:\games\Wrath of the Lich King\Data` com o locale de `wow335a` produzia crash
em `CShaderEffect::SetDefaultShaders` por `s_curEffect` nulo, pois
`Shaders\Effects\Particle.wfx` não existia nesse conjunto. O `Wow.exe` original
crashava no mesmo ponto com esses dados misturados; com o conjunto completo de
`wow335a` o problema não ocorre.

## Ressalvas

- Nenhum dos repositórios tem licença: são decompilações de uma obra da
  Blizzard e não podem ser licenciadas por quem as produziu. Uso local/privado
  não recebe garantia jurídica.
- O build Win32 só linka com stubs locais (`Win32Stubs.cpp`) e o executável
  resultante não abre janela; ele serve para conferência de layouts.
- Login e conexão ao worldserver validados contra `10.1.2.16`; entrada no
  mundo (carregar personagem) ainda não foi validada.
- O conjunto de dados de `C:\games\wow335a` está completo; os MPQs de
  `C:\games\Wrath of the Lich King\Data` são de outra instalação e não devem
  ser misturados com o locale de `wow335a`.
