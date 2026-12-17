# PE Layout e Imports

Alvo: `Wow.exe` 3.3.5a build 12340 (PE32 x86, MSVC 8).

## Seções

| Seção | VA | VirtualSize | Raw offset | RawSize | Características |
|---|---|---|---|---|---|
| `.text` | `0x00401000` | `0x005DD3B3` | `0x00000400` | `0x005DD400` | código, execute/read |
| `.rdata` | `0x009DF000` | `0x000D6679` | `0x005DD800` | `0x000D6800` | read-only data |
| `.data` | `0x00AB6000` | `0x0031A508` | `0x006B4000` | `0x00078E00` | read/write (BSS grande: +2,6 MB não inicializados) |
| `.zdata` | `0x00DD1000` | `0x00001000` | `0x0072CE00` | `0x00001000` | dados comprimidos (carregados em runtime) |
| `.tls` | `0x00DD2000` | `0x00000019` | `0x0072DE00` | `0x00000200` | thread-local storage |
| `.rsrc` | `0x00DD3000` | `0x00029AD0` | `0x0072E000` | `0x00029C00` | recursos (ícones, versão, manifesto…) |

`SizeOfImage = 0x9FD000`. Sem relocações práticas (ImageBase fixo em `0x400000`,
DynamicBase desabilitado) — todos os endereços absolutos no código são
equivalentes aos RVAs + `0x400000`, o que facilita documentar endereços.

## Imports estáticos (16 DLLs)

| DLL | Funções | Uso provável |
|---|---|---|
| KERNEL32.dll | 173 | base do runtime Win32 |
| OPENGL32.dll | 70 | renderer OpenGL (D3D9 é carregado dinamicamente) |
| USER32.dll | 74 | janela/input |
| WS2_32.dll | 32 | sockets (rede do jogo) |
| GDI32.dll | 29 | fontes 2D/fallback |
| WINMM.dll | 22 | áudio/timers |
| ADVAPI32.dll | 13 | registro/cripto |
| WININET.dll | 12 | HTTP (patcher, atualizações) |
| IMM32.dll | 9 | IME |
| HID.DLL | 8 | dispositivos HID |
| MSACM32.dll | 6 | codecs de áudio |
| SETUPAPI.dll | 6 | enumeração de dispositivos |
| ole32.dll | 6 | COM |
| VERSION.dll | 3 | verificação de versão do SO |
| SHELL32.dll | 2 | shell |
| DINPUT8.dll | 1 | DirectInput8Create |
| DivxDecoder.dll | 4 | vídeo/cinematics |

## DLLs carregadas dinamicamente (via strings)

`d3d9.dll` (renderer Direct3D 9), `dsound.dll`, `dsound3d.dll`, `openal32.dll`,
`avicap32.dll`, `msvfw32.dll`, `wmvcore.dll`, `oleacc.dll`, `oledlg.dll`,
`psapi.dll`, `rasapi32.dll`, `secur32.dll`, `security.dll`, `sensapi.dll`,
`powrprof.dll`, `mpr.dll`, `comdlg32.dll`, `avrt.dll`, `ntdll.dll`,
`mscoree.dll`, `Survey.dll`.

Observações:
- O cliente suporta **dois renderers**: OpenGL (import estático) e D3D9
  (carregado sob demanda). A escolha é configurável no `Config.wtf` (`gxApi`).
- Áudio pode usar DirectSound, OpenAL ou o próprio engine FMOD-based
  (`fmod` style API interna).

## Diretórios PE observados

- **TLS**: diretório presente (VA `0xDD2000`, raw `0x72DE00`); array em `0x9E0AF4`
  com **zero callbacks registrados**.
- **Load config**: ausente (sem SafeSEH/CFG declarados no header).
- **Authenticode**: tabela de certificados presente (assinatura Blizzard; validade
  não verificada).
- **Debug**: diretório de debug presente (registro PDB).
- **Recursos** (`_rea/pe-resources.json`):
  - tipos padrão: ícones (`#3`, `#14` ICO), cursores (`#1`, `#12` CUR),
    version info (`#16`), manifesto (`#24`);
  - tipos proprietários: `BLIZZARDCOMPONENT`, `DATA` com `__GDF_THUMBNAIL` e
    `__GDF_XML` em 12 idiomas, e `BLIZZARDKEY` (`#256`).

## Contagem de imports por DLL

| DLL | Funções |
|---|---|
| KERNEL32.dll | 173 |
| OPENGL32.dll | 70 |
| USER32.dll | 74 |
| WS2_32.dll | 32 |
| GDI32.dll | 29 |
| WINMM.dll | 22 |
| ADVAPI32.dll | 13 |
| WININET.dll | 12 |
| IMM32.dll | 9 |
| HID.DLL | 8 |
| MSACM32.dll | 6 |
| SETUPAPI.dll | 6 |
| ole32.dll | 6 |
| DivxDecoder.dll | 4 |
| VERSION.dll | 3 |
| SHELL32.dll | 2 |
| DINPUT8.dll | 1 |

Lista completa por DLL: `_rea/imports-by-dll.txt`.

## Próximos passos
- [x] PE estático: seções, imports, TLS, recursos
- [ ] Mapear entry point e inicialização
- [ ] Localizar dispatcher de opcodes de rede
