# Mapa do Engine (a partir de metadados estáticos)

Fontes: 201 caminhos de `.cpp` embutidos nas strings do binário e 405 nomes de
classe RTTI (`docs/_rea/source-paths.txt`, `rtti-clean.txt`). São declarações do
binário sobre si mesmo — úteis como mapa, não como código-fonte.

Identidade de build (diretório de debug/PDB):
`d:\BuildServer\WoW\1\work\WoW-code\branches\wow-patch-3_3_5_A-BNet\WoW\Bin\Wow.pdb`

## Grupos observados

### UI / Frames
| Área | Arquivos / classes |
|---|---|
| Frames de jogo | `ActionBarFrame`, `ChatFrame`, `ChatBubbleFrame`, `ContainerFrame`, `GuildBankFrame`, `LootFrame`, `MerchantFrame`, `MinimapFrame`, `NamePlateFrame`, `PaperDollInfoFrame`, `PartyFrame`, `SpellBookFrame`, `TaxiMapFrame`, `TradeFrame`, `TradeSkillFrame`, `DressUpModelFrame`, `ClassTrainerFrame`, `Calendar`, `CalendarEvent` |
| Kit simples | `CSimpleFrame`, `CSimpleRender`, `CSimpleFont`, `CSimpleEditBox`, `CSimpleHTML`, `CSimpleMovieFrame`, `CSimpleHyperlinkedFrame`, `CSimpleMessageFrame`, `CSimpleMessageScrollFrame`, `CSimpleAnim` |
| Bindings | `UIBindings.cpp`, `UIMacros.cpp`, `UIMacroOptions.cpp`, `ScriptEvents.cpp`, `SimpleScript.cpp`, classes `CG*Frame` (ex.: `CGChatBubbleFrame`, `CGMinimapFrame`, `CGWorldFrame`, `CGTooltip`) |

### Renderização (Gx)
- `CGxDevice*`: `CGxDevice.cpp`, `CGxD3dDevice.cpp`, `CGxDeviceD3d.cpp`,
  `CGxD3d9ExDevice.cpp`, `CGxD3d9ExTexture.cpp`, `CGxDeviceD3d9Ex.cpp`,
  `CGxDeviceOpenGl.cpp`.
- Classes: `CGxShader`, `CGxFormat`, `CGxFont`, `CGxPool`, `CGxStateBom`,
  `CGxString`, `CGxStringBatch`, `CGxTexCache`, `CGxuLight`, `CGxPushedRenderState`.
- Modelos: `M2Scene.cpp`, `M2Shared.cpp`, `ModelBlob.cpp`, `CharacterModelBase.cpp`,
  `DanceStudio.cpp`.
- Texturas: `Texture.cpp`, `TextureBlob.cpp`, `tga.cpp`, `ShaderEffectManager.cpp`,
  `EffectGlow.cpp`, `FFXEffects.cpp`.

### Mapa / terreno
`Map.cpp`, `MapArea.cpp`, `MapChunk.cpp`, `MapChunkLiquid.cpp`, `MapLoad.cpp`,
`MapMem.cpp`, `MapObjRead.cpp`, `DetailDoodad.cpp`, `LAYER.CPP`.

### Áudio
`SoundEngine.cpp`, `SoundInterface2Internal.cpp`, `SoundInterface2VoiceChat.cpp`,
`SoundInterface2ZoneSounds.cpp`, `OggDecompress.cpp`, `ComSatClient.cpp`,
`ComSatSoundIOSoundEngine.cpp`, `EZ_LCD.cpp`, `EZ_LCD_Page.cpp`, `LCD.CPP`,
`LCDGfxBase.cpp`.

### Rede / conexão
`NetClient.cpp`, `WowConnection.cpp`, `RealmList.cpp`, `Login.cpp`, `Client.cpp`,
`ClientServices.cpp`, `BattlenetLogin.cpp`, `BattlenetUI.cpp`, `Grunt.cpp`,
`GruntLogin.cpp`, `Tumor.cpp`, `TumorManager.cpp` (stack Battle.net),
`WardenClient.cpp` (anti-cheat).

### Sistemas de dados / arquivos
`SFile2-Core.cpp` (MPQ/SFile), `FileCache.cpp`, `DBCache.cpp`, `DBClient.cpp`,
`WDataStore.cpp`, `DynamicString.cpp`, `RCString.cpp`, `cmemblock.cpp`,
`CDataAllocator.cpp`, `CDataRecycler.cpp`, `src\lmemPool.cpp`.

### Objetos do mundo
`ObjectMgrClient.cpp`, `ObjectAlloc.cpp`, `Unit_C.cpp`, `Player_C.cpp`,
`Item_C.cpp`, `Spell_C.cpp`, `Trade_C.cpp`, `GameObject_C.cpp`,
`DynamicObject_C.cpp`, `Corpse_C.cpp`, `Movement_C.cpp`, `MovementShared.cpp`,
`UnitCombat_C.cpp`, `UnitCombatLog_C.cpp`, `UnitMissileTrajectory_C.cpp`,
`UnitSound_C.cpp`, `UnitVehicle_C.cpp`, `Vehicle_C.cpp`, `VehicleCamera_C.cpp`,
`VehiclePassenger_C.cpp`, `Minigame_C.cpp`.

### Plataforma (W32)
`W32\OsCall.cpp`, `OsClipboard.cpp`, `OsIME.cpp`, `OsSecureRandom.cpp`,
`OsTcp.cpp`, `OsURLDownload.cpp`, `OsVersionHash.cpp`, `Path.cpp`, `SLock.cpp`,
`SThread.cpp`, `TimeManager.cpp`, `InputControl.cpp`, `hidmanagerimpl.cpp`,
`Cursor.cpp`.

### Inicialização / domínio
`EvtSched.cpp`, `EvtTimer.cpp`, `SEvt.cpp`, `SCmd.cpp`, `SComp.cpp`, `SBig.cpp`,
`Profile.cpp`, `Prop.cpp`, `WorldParam.cpp`, `DeclinedWords.cpp`,
`KnowledgeBase.cpp`, `LoadingScreen.cpp`, `PatchDownloadGlue.cpp`,
`SurveyDownloadGlue.cpp`, `ScanDLLGlue.cpp`, `SSignature.cpp`,
`CheckExecutableSignature.cpp`, `XMLTree.cpp`.

## Observações
- Renderer tem implementações D3D9Ex **e** OpenGL (`CGxDeviceOpenGL`).
- Scripting é Lua 5.1.1 (string de copyright presente).
- O cliente fala Battle.net ("BNet" no nome do branch) além do protocolo de world clássico.
