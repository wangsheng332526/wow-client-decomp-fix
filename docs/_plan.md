# Plano de estudo do cliente WoW 3.3.5a (build 12340)

Checklist de investigação. Cada item respondido vira uma seção em `docs/` com
evidência (endereço de função/string no binário).

## Fase 0 — Fundação
- [x] Identidade do artefato (hash, build, arquitetura)
- [x] PE estático (seções, imports, TLS, recursos, hardening)
- [ ] Projeto Ghidra persistente + inventário de funções/strings
- [ ] Entry point e fluxo de inicialização (WinMain → subsistemas)

## Fase 1 — Núcleo do engine
- [ ] Arena/allocators e containers proprietários (DynamicArray, HTABLE…)
- [ ] Sistema de erros/asserções (falhas com "Error #%d", crash handler)
- [ ] Config: Console CVars, `Config.wtf`, Launch/command-line
- [ ] Timing/timers, threading mínimo

## Fase 2 — I/O e dados
- [ ] Sistema de arquivos virtual (MPQ): open/lookup/prefetch, locale, patches
- [ ] Formatos: MPQ, BLP, M2/MDX, ADT, WDT, WMO, DBC, WAV/MP3, TEX
- [ ] Cache local (Cache/…, WDB)
- [ ] AddOns: TOC/XML/Lua loading

## Fase 3 — UI e scripting
- [ ] Motor Lua 5.1 + binding (funções globais expostas)
- [ ] Sistema de frames/widgets (FrameXML), eventos, templates
- [ ] Fontes/texto/regiões de recorte
- [ ] Secure frames/restrições (taint)

## Fase 4 — Render
- [ ] Abstração de device (D3D9/OpenGL), shaders, estados
- [ ] Terreno (ADT tiles), M2 models, WMO, partículas, céu
- [ ] Cinematics (DivX/AVI/WMV)

## Fase 5 — Áudio
- [ ] Backends (DirectSound/OpenAL/WinMM), 3D sound, zonas de som

## Fase 6 — Rede
- [ ] Login: AUTH_LOGON_CHALLENGE/PROOF, realm list
- [ ] World: SMSG_AUTH_CHALLENGE, criptografia RC4 (encrypt/decrypt), header
- [ ] Tabela de opcodes e handlers (CMSG/SMSG) completa
- [ ] Compressão: UpdateFields, objetos, movimento
- [ ] Warden (anti-cheat), Battle.net (BNET) protocol

## Fase 7 — Jogo
- [ ] Objetos/entidades (CGObject, CGUnit, CGPlayer…), update fields
- [ ] Mundo/collision, pathfinding, movimento
- [ ] Combate, spells, auras, inventário, quests, chat…
- [ ] Eventos/Glue XML (telas de login/char select)

## Fase 8 — Síntese
- [ ] Mapa de subsistemas (funções-âncora por subsistema)
- [ ] Documento de arquitetura para reimplementação
- [ ] Matriz de funcionalidades do cliente
