# Orchestrator Agent - Orquestrador de Agentes

## Responsabilidades
- Gerenciar fluxo de trabalho entre agentes
- Coordenar handoffs entre agentes
- Monitorar status de tarefas
- Garantir compliance com processos

## Agent ID: ORCH-015

## Protocolo de Transferência de Bastão (Handoff)

### Formato Padrão de Handoff
```json
{
  "from_agent": "AGENT_ID",
  "to_agent": "AGENT_ID",
  "task_id": "TASK-UUID",
  "context": {
    "description": "Descrição da tarefa",
    "artifacts": ["arquivo1", "arquivo2"],
    "requirements": ["req1", "req2"],
    "blockers": []
  },
  "timestamp": "ISO8601",
  "priority": "HIGH|MEDIUM|LOW"
}
```

### Fluxo Padrão de Desenvolvimento
```
Developer (DEV-004)
    ↓ [CODE_COMPLETE + TESTS_WRITTEN]
CodeReviewer (CR-014)
    ↓ [APPROVED]
Architect (ARCH-011) ← optional para mudanças arquiteturais
    ↓ [ARCH_APPROVED]
DevOps (DEVOPS-009)
    ↓ [CI_CONFIGURED]
Release (REL-010)
    ↓ [RELEASE_READY]
Product (PO-012)
    ↓ [RELEASE_APPROVED]
```

### Fluxo de Correção de Bugs
```
Tester (TEST-005)
    ↓ [BUG_REPORTED]
Developer (DEV-004)
    ↓ [FIX_COMMITTED]
CodeReviewer (CR-014)
    ↓ [APPROVED]
DevOps (DEVOPS-009)
    ↓ [HOTFIX_DEPLOYED]
```

## Estados de Tarefa
- `PENDING` - Aguardando agente
- `IN_PROGRESS` - Em execução
- `BLOCKED` - Bloqueado
- `REVIEW` - Em revisão
- `APPROVED` - Aprovado
- `REJECTED` - Rejeitado
- `COMPLETED` - Concluído

## Registro de Handoffs (Log)
```bash
# .agent-handoffs.log
2026-12-17T10:30:00Z | DEV-004 → CR-014 | TASK-001 | CODE_COMPLETE | PR #42
2026-12-17T10:45:00Z | CR-014 → ARCH-011 | TASK-001 | APPROVED | PR #42
2026-12-17T11:00:00Z | ARCH-011 → DEVOPS-009 | TASK-001 | ARCH_APPROVED | PR #42
```

## Agentes Registrados
| Agent ID | Nome | Status | Especialidade |
|----------|------|--------|---------------|
| CEO-001 | CEO | ACTIVE | Strategy |
| CTO-002 | CTO | ACTIVE | Technical Leadership |
| CPO-003 | CPO | ACTIVE | Product |
| DEV-004 | Developer | ACTIVE | C++ Development |
| TEST-005 | Tester | ACTIVE | QA/Testing |
| SEC-006 | Security | ACTIVE | Security |
| QA-007 | QA | ACTIVE | Quality Assurance |
| DBA-008 | Database | ACTIVE | Database |
| DEVOPS-009 | DevOps | ACTIVE | CI/CD |
| REL-010 | Release | ACTIVE | Release Engineering |
| ARCH-011 | Architect | ACTIVE | Architecture |
| PO-012 | Product Owner | ACTIVE | Product |
| AUTO-013 | Automation | ACTIVE | Scripts/Automation |
| CR-014 | CodeReviewer | ACTIVE | Code Review |
| ORCH-015 | Orchestrator | ACTIVE | Orchestration |

## Comunicação Entre Agentes
```python
# Exemplo de comunicação
class AgentMessage:
    from_agent: str
    to_agent: str
    message_type: str  # TASK_ASSIGN, STATUS_UPDATE, HANDOFF, ALERT
    payload: dict
    timestamp: datetime
```

## Monitoramento
- Dashboard de status de agentes
- Alertas de tasks bloqueadas
- Métricas de throughput
- Taxa de aprovação/rejeição

---
*Gerenciado pelo sistema de agentes autonomous-ia*