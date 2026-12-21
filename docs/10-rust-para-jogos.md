# Rust para jogos - pesquisa (nao executada)

Pesquisa solicitada em 2026-12-21. Nada foi migrado: este documento apenas
consolida o que foi levantado e a recomendacao para este projeto.

## Resumo

Rust e excelente para **motores, ferramentas e servidores**, mas e considerado
**subotimo para o jogo inteiro**, sobretudo em iteracao rapida (o que mais pesa
em desenvolvimento de jogos). Para o wow-client-decomp, o ponto decisivo e
outro: o projeto e uma **decompilacao fiel do Wow.exe 3.3.5a**.

## Pontos fortes (confirmados pelas fontes)

- Desempenho proximo de C/C++ "por padrao".
- Seguranca de memoria e de threads garantida pelo compilador (ownership).
- Tooling de primeira: cargo, testes, mensagens de erro.
- Enums e pattern matching muito bons para modelar estados de jogo.
- Interoperabilidade com C (ABI C) permite misturar com o codigo existente.

## Pontos fracos (confirmados pelas fontes)

- **Borrow checker x iteracao**: jogos sao maquinas de estado com requisitos
  que mudam toda hora; Rust obriga refatoracoes frequentes antes de testar uma ideia.
- **Tempo de compilacao** alto (LLVM + macros procedurais sem incremental).
- Engines Rust puras (Bevy, Fyrox) ainda sao imaturas para jogos grandes;
  Bevy tem performance de renderizacao "nivel Unity".
- Ecosistema de UI/ferramentas visuais fragmentado.

Fontes: forum users.rust-lang.org, HN (Bevy 0.12), loglog.games ("Leaving Rust
gamedev"), godot-rust (gdext), rodneylab.com, nippleofanape.codeberg.page.

## Opcoes no mercado (2025)

| Caminho | Maturidade | Observacao |
|---|---|---|
| Godot + gdext (Rust) | Alta | Mais pragmatico para jogos completos |
| Bevy (Rust puro) | Media | Otimo para simulacao/ECS, imaturo em 3D |
| Fyrox (Rust puro) | Media | Engine com editor |
| macroquad | Alta (2D) | Simples, bom para jogos 2D |
| Engine propria em Rust | Alta | Rust brilha em motores/ferramentas |

## Aplicacao ao wow-client-decomp

**Nao migrar o cliente para Rust.** Motivos:

1. O valor do projeto e a fidelidade ao binario original (offsets, layouts,
   comportamento). Reescrever em Rust jogaria isso fora.
2. O codigo C++ decompilado compila hoje (x64 e Win32) e passa 327 testes.
3. A comunidade de emulacao WoW e toda C/C++ (TrinityCore, MaNGOS, AscEmu).

**Onde Rust faria sentido (se algum dia):**

- Ferramentas de engenharia reversa (parsers de DBC/DB2, analise de diff com o binario).
- Utilitarios de build/teste.
- Servicos auxiliares (autenticacao, emulacao de servidor).

O ambiente local ja possui rustc/cargo 1.100.1, entao qualquer ferramenta futura
pode ser prototipada sem instalacao adicional.

## Recomendacao

Manter C++17 no cliente. Adotar Rust apenas em ferramentas novas, se houver
necessidade concreta. Nenhuma migracao foi executada.
