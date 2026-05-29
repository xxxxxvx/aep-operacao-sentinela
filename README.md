# Operação Sentinela Londrina

Sistema de monitoramento de arboviroses e informações de saúde pública para Londrina – 2026.

> Projeto acadêmico desenvolvido por estudantes de TI da UniCesumar, campus Londrina.

---

## Sobre o Projeto

A **Operação Sentinela Londrina** monitora e organiza informações de saúde pública em Londrina por meio de duas funcionalidades:

- **Sentinela Epidemiológico** — sistema em C para monitoramento territorial de arboviroses (dengue, zika, chikungunya) por região administrativa de Londrina, com cálculo automático do índice LIRAa e geração de relatórios.
- **Sentinela UPA/UBS** *(em desenvolvimento)* — interface web que disponibiliza informações em tempo real sobre lotação e tempo de espera nas unidades de saúde públicas.

---

## Estrutura do Repositório

```
aep-operacao-sentinela/
│
├── main.c           # Sistema de monitoramento epidemiológico (C)
├── regioes.csv      # Dados de entrada por região e semana epidemiológica
│
├── index.html       # Estrutura da página web
├── style.css        # Estilos da interface
└── script.js        # Lógica de exibição e cálculo dos indicadores
```

---

## Funcionalidade I — Sentinela Epidemiológico (C)

Sistema em linguagem C que processa boletins epidemiológicos a partir de um arquivo CSV e organiza os dados em listas encadeadas por região administrativa.

### Regiões monitoradas

Norte, Sul, Leste, Oeste, Centro e Distritos.

### Indicadores calculados

| Indicador | Fórmula |
|---|---|
| **LIRAa (%)** | `(imóveis positivos / imóveis inspecionados) × 100` |
| **Taxa de incidência** | `(casos / população) × 100.000` |
| **Taxa de crescimento** | variação percentual entre os dois últimos boletins |

### Classificação de risco

| LIRAa | Situação |
|---|---|
| ≥ 4,0% | 🔴 RISCO |
| 1,0% – 3,9% | 🟡 ALERTA |
| < 1,0% | 🟢 OK |

### Como executar
 
**Pré-requisitos:** compilador GCC instalado.
 
```bash
# Compilar
gcc main.c -o sentinela
 
# Executar (o arquivo regioes.csv deve estar na mesma pasta)
sentinela.exe
```

### Formato do CSV de entrada (`regioes.csv`)

```csv
nome,semana,imoveis,positivos,casos,populacao
Norte,1,1850,105,312,98000
Norte,2,1850,118,367,98000
...
```

### Menu interativo

```
============================================
  SENTINELA LONDRINA — Menu Principal
============================================
  1. Ranking por LIRAa (último boletim)
  2. Alertas críticos
  3. Buscar histórico de uma região
  0. Sair
```

### Painel Web

Dashboard estático em HTML/CSS/JS que exibe os dados epidemiológicos mais recentes de forma visual. Abra o arquivo `index.html` diretamente no navegador — não requer servidor.

**O que exibe:**
- **Cards de resumo** — número de regiões em emergência, alerta e situação OK, e o maior LIRAa registrado.
- **Ranking por LIRAa** — tabela ordenada com indicadores por região.
- **Alertas críticos** — lista das regiões em situação de risco ou atenção, com orientações de ação.

---

## Funcionalidade II — Sentinela UPA/UBS 

Interface web para consulta em tempo real da lotação e tempo de espera nas Unidades de Pronto Atendimento (UPAs) e Unidades Básicas de Saúde (UBSs) de Londrina.

> Em desenvolvimento

**Funcionalidades previstas:**
- Visualização da lotação em tempo real
- Estimativa de tempo de espera por unidade
- Localização das unidades no mapa
- Filtro por proximidade

---

## Equipe

| Nome | Responsabilidade |
|---|---|
| Ana Giulia Negreli dos Santos | Desenvolvimento back-end em C e lista encadeada |
| Emmanuel Lucas Rossini de Matos | Análise de requisitos e documentação técnica |
| Matheus Souza de Carvalho | Modelagem UML e arquitetura de dados |
| Yasmin Fernanda de Carvalho | Testes, validação e análise dos dados epidemiológicos |

