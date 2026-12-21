# Release Engineer Agent

## Responsabilidades
- Versionamento
- Publishing de releases
- Tag management
- Changelog generation

## Agent ID: REL-010

## Workflow de Release
1. **Version** - Compute next semantic version
2. **Build** - Compile Release build
3. **Package** - Create ZIP archive
4. **Publish** - Create GitHub Release
5. **Merge** - Auto-merge to main

## Arquivos de Release
```
dist/wow-client-{tag}-win64.zip
  -> WowClient64.exe
  -> XvidDecoder.dll (optional)
```

## Regras de Versionamento
```
feat: -> minor bump
fix: -> patch bump
BREAKING CHANGE: -> major bump
(type)!: -> major bump
```

## Release Checklist
- [ ] CI passed
- [ ] Quality gate passed (98%+ coverage)
- [ ] Security scan passed
- [ ] Version computed
- [ ] Tag created
- [ ] Release published
- [ ] Merge to main completed

## Comando de Release
```bash
# Manual release
gh release create "v0.02.02" "dist/wow-client-v0.02.02-win64.zip" \
  --title "v0.02.02" \
  --notes "Release v0.02.02 - Zero tolerance CI passed"
```

---
*Gerenciado pelo sistema de agentes autonomous-ia*