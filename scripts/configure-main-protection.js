/**
 * CTO/Tech Lead - Branch Protection Configuration Script
 * Configures main branch protection for wow-client-decomp repository
 */

const GITHUB_TOKEN = process.env.GITHUB_TOKEN || process.env.GH_TOKEN;
const REPO_OWNER = 'wow-client';
const REPO_NAME = 'wow-client-decomp';
const MAIN_BRANCH = 'main';

const branchProtectionConfig = {
  required_status_checks: {
    strict: true,
    contexts: [
      "Build (x64 Release)",
      "SonarQube Analysis",
      "Security Scan"
    ]
  },
  enforce_admins: true,
  required_pull_request_reviews: {
    dismiss_stale_reviews: true,
    require_code_owner_reviews: false,
    required_approving_review_count: 1
  },
  restrictions: null,
  allow_force_pushes: false,
  allow_deletions: false,
  block_creates: true,
  required_linear_history: true
};

async function configureBranchProtection() {
  if (!GITHUB_TOKEN) {
    console.log('⚠️  GITHUB_TOKEN não encontrado');
    console.log('\n📋 Instruções para configuração manual:');
    console.log(`1. Acesse: https://github.com/${REPO_OWNER}/${REPO_NAME}/settings/branches`);
    console.log('2. Clique em "Add rule" em Branch protection rules');
    console.log('3. Configure:');
    console.log('   - Branch name pattern: main');
    console.log('   - Require pull request: ✓');
    console.log('   - Require status checks: ✓');
    console.log('   - Status checks: Build (x64 Release), SonarQube Analysis, Security Scan');
    console.log('   - Include administrators: ✓');
    return false;
  }

  const response = await fetch(
    `https://api.github.com/repos/${REPO_OWNER}/${REPO_NAME}/branches/${MAIN_BRANCH}/protection`,
    {
      method: 'PUT',
      headers: {
        'Authorization': `token ${GITHUB_TOKEN}`,
        'Accept': 'application/vnd.github.v3+json',
        'Content-Type': 'application/json'
      },
      body: JSON.stringify(branchProtectionConfig)
    }
  );

  if (response.ok) {
    console.log('✅ Branch protection configurada com sucesso!');
    console.log('Status checks obrigatórios:');
    branchProtectionConfig.required_status_checks.contexts.forEach(ctx => {
      console.log(`   - ${ctx}`);
    });
    return true;
  } else {
    console.log('❌ Erro ao configurar branch protection');
    return false;
  }
}

configureBranchProtection();