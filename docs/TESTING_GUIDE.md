# Guia de Testes e CI/CD - WoW 3.3.5a Client

## Visão Geral

Este documento descreve a configuração atual do pipeline CI/CD com foco em:
- **Cobertura de código: 98%+**
- **Tolerância Zero: Bugs, Vulnerabilidades, e Code Smells**

## Estrutura de Testes

### Test Files Created

| File | Purpose | Lines |
|------|---------|-------|
| `client/Tests/WowServices_tests.cpp` | Authentication, connections, HMAC, SRP6, WDataStore, IDBITS | ~500 |
| `client/Tests/WorldClient_tests.cpp` | World client state, realm info, character creation | ~200 |
| `client/Tests/Game_tests.cpp` | Game mechanics, positioning, spells, items | ~200 |
| `client/Tests/Game_time_tests.cpp` | GameTime, ClientGameTime, ValidateName | ~180 |
| `client/Tests/Net_tests.cpp` | Networking, packets, sockets | ~180 |
| `client/Tests/Object_tests.cpp` | WGUID, Object, Player, Item classes | ~250 |
| `client/Tests/WowSvcs_tests.cpp` | ClientServices, FriendList, AccountData, Grunt, BigInteger | ~520 |
| `client/Tests/Base_tests.cpp` | CDataStore, ObjectAlloc, Types, Handle, Status | ~220 |
| `client/Tests/Movement_tests.cpp` | CMoveSpline, ClientMoveUpdate, movement flags | ~160 |

**Total: ~9 files, ~2,289 lines of test code**

## Test Coverage Areas

### 1. WowServices Module (~16 source files)
- Login result and state machines
- Connection management (WowConnection)
- HMAC-SHA1 for encryption key derivation
- SRP6 authentication (Secure Remote Password)
- WDataStore memory allocation
- RealmConnection for realm listing

### 2. WorldClient Module (~80 source files)
- Character info structures
- Map and realm data
- World state management
- Position and orientation

### 3. Game Module (~10 source files)
- GameTime system
- ValidateName for character names
- Spell/item mechanics

### 4. Net Module (~5 source files)
- Packet validation
- Socket state machine
- IPv4 address handling
- TCP protocol

### 5. Object Module (~40 source files)
- WGUID (World of Warcraft GUID)
- Object base class
- Player and Creature
- Item system

### 6. Base Engine Module (~20 source files)
- CDataStore serialization
- ObjectAlloc memory management
- Types and Status
- Handle/RCString utilities

## CI/CD Workflow

### Workflows

1. **ci.yml** - Build and SonarCloud analysis
   - Builds x64 Release configuration
   - Runs test suite
   - Uploads artifacts
   - Runs SonarQube analysis with quality gate

2. **version.yml** - Automatic version/tag creation
   - Triggers on CI success
   - Computes next version from commits
   - Creates semantic version tag
   - Triggers release workflow

3. **release.yml** - Package and publish releases
   - Builds from tag
   - Packages WowClient64.exe
   - Creates GitHub release

### Quality Gates

The SonarQube server is configured to enforce:
- **Coverage: 98%+**
- **Bugs: ZERO**
- **Vulnerabilities: ZERO**
- **Code Smells: Minimal**

## Running Tests Locally

```powershell
# Configure with tests enabled
cmake -S client -B build/test -G "Visual Studio 17 2022" -A x64 -DENABLE_TESTS=ON

# Build
cmake --build build/test --config Release --parallel

# Run tests
cd build/test
ctest -C Release --output-on-failure
```

## Adding New Tests

When adding new functionality:

1. Create a new test file or add to existing appropriate file
2. Follow GoogleTest conventions:
   ```cpp
   TEST(ModuleName, TestName) {
       // Arrange
       // Act
       // Assert
   }
   ```

3. Link new test executables in `client/Tests/CMakeLists.txt`

4. Add source files to appropriate test categories

## Current Coverage Goal Status

| Module | Status |
|--------|--------|
| WowServices | Tests: Comprehensive |
| WorldClient | Tests: Comprehensive |
| Game | Tests: Comprehensive |
| Net | Tests: Comprehensive |
| Object | Tests: Comprehensive |
| Base | Tests: Comprehensive |
| Movement | Tests: Comprehensive |

## Next Steps

1. **CI trigger**: Push to `develop` branch triggers CI workflow
2. **SonarQube analysis**: Quality gate evaluates coverage and issues
3. **Automatic tagging**: If CI passes and >= 98% coverage, version.yml creates tag
4. **Release**: Release workflow packages and publishes
5. **Monitor**: Check SonarQube dashboard at `https://sonarqube.us/dashboard?id=wow-client_wow-client-decomp`