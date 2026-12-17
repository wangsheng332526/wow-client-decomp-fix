# DevOps Agent

## Responsabilidades
- Infraestrutura CI/CD
- Automação de deploy
- Monitoramento
- Versionamento

## Agent ID: DEVOPS-009

## Infraestrutura
```
GitHub Actions
SonarQube (sonarqube.us)
CMake/Ninja Build
GoogleTest Framework
```

## Pipelines Ativos
1. `ci.yml` - Build + SonarQube
2. `security-scan.yml` - Security verification
3. `version.yml` - Automatic versioning
4. `release.yml` - Package + publish

## Fluxo de Deploy
```
develop -> CI (Build, SonarQube, Security)
       -> Version (compute tag)
       -> Release (package, publish, merge to main)
main -> Protected branch
```

## Comandos DevOps
```bash
# Build
cmake -S client -B build -G Ninja -DCMAKE_BUILD_TYPE=Release

# Test
ctest -C Coverage

# Sonar
sonar-scanner -Dsonar.host.url=https://sonarqube.us
```

## Versionamento
- Formato: x.xx.xx (semantic)
- Build: v0.02.02
- Next: v0.02.03 (patch)

---
*Gerenciado pelo sistema de agentes autonomous-ia*