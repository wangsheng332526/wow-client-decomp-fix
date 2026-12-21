# Mapeamento de instancias de template (status)

Ultima varredura: 2026-12-21 (sessao de portabilidade).

O banco `symbols/wow.dbd` guarda o veredito de cada endereco analisado.
As tags `OFFSET` em `client/Engine/Source/Storm/H/stpl.h` listam as
instanciacoes de cada template ja mapeadas.

## Instancias mapeadas nesta fase

| Template | Enderecos adicionados |
|---|---|
| `TSList<T, TGetLink>::Clear` | `0x006BBB00`, `0x006C58F0`, `0x007CCB50`, `0x005ED9A0`, `0x004F15E0` |
| `TSFixedArray<T>::~TSFixedArray` | `0x007BA0E0<CMapChunkBufBlock>` |
| `Blizzard::Util::HashMap<K,V>::~HashMap` | `0x00433B50` (tag no destrutor inline em `HashMap.h`) |

## Varreduras que nao encontraram novas instancias

Fonte: funcoes do gap sem entrada no banco, lidas de `decomp/functions`.
Criterios estruturais aplicados ao pseudocodigo.

| Template / padrao | Criterio | Resultado |
|---|---|---|
| `TSList<T>::Clear` | `Head` em loop + unlink + `SMemFree(typeid(T))` | 5 achados, todos mapeados |
| `TSList<T>::UnlinkAll` | `Head` em loop + unlink, sem free | 0 |
| `TSFixedArray<T>::~TSFixedArray` | loop `m_count` + destrutor do elemento + `SMemFree(m_data)` | 0 novos (todos ja listados) |
| `TSFixedArray<T>::ReallocData` | `SMemReAlloc` + `in_ECX` | 0 |
| `TSHashTable<T,TKey>::Destroy` | sentinela `0xFFFFFFFF` + `InternalClear` + `Clear` | nenhum candidato conclusivo |
| `TSCGrowableArray<T,N>::~TSCGrowableArray` | sentinela `0xFFFFFFFF` + destrutor dinamico | nenhum candidato conclusivo |

## O que sobra no gap

Os candidatos restantes sao, na maioria:

- destrutores estaticos de globais (fragmentos de `__cxa_atexit`);
- conversoes FPU/`_ftol2` e rotinas da CRT;
- instanciacoes de `std::string`, `std::vector`, `std::map`, `std::_Tree`;
- bibliotecas embutidas (ogg/vorbis, bzip2, lua);
- corpos `blocked` por `unaff_EBP`/jumptable nao recuperada.

Sem nomes de simbolos no binario, essas funcoes nao podem ser atribuidas a
uma classe do cliente apenas pelo cache. Uma tentativa de mapea-las seria
adivinhacao.
