const regioes = [
  { nome: "Norte",     imoveis: 1850, positivos: 105, casos: 312, pop: 98000  },
  { nome: "Sul",       imoveis: 2100, positivos: 42,  casos: 198, pop: 112000 },
  { nome: "Leste",     imoveis: 1640, positivos: 87,  casos: 276, pop: 94000  },
  { nome: "Oeste",     imoveis: 1920, positivos: 21,  casos: 145, pop: 108000 },
  { nome: "Centro",    imoveis: 2300, positivos: 138, casos: 520, pop: 130000 },
  { nome: "Distritos", imoveis: 980,  positivos: 12,  casos: 67,  pop: 58000  },
];

regioes.forEach(r => {
  r.liraa = parseFloat((r.positivos / r.imoveis * 100).toFixed(2));
  r.taxa  = parseFloat((r.casos / r.pop * 100000).toFixed(1));
  r.sit   = r.liraa >= 4 ? "RISCO" : r.liraa >= 1 ? "ALERTA" : "OK";
});

regioes.sort((a, b) => b.liraa - a.liraa);

const nRisco  = regioes.filter(r => r.sit === "RISCO").length;
const nAlerta = regioes.filter(r => r.sit === "ALERTA").length;
const nOk     = regioes.filter(r => r.sit === "OK").length;

document.getElementById("cards").innerHTML = `
  <div class="card"><div class="lbl">Emergência</div><div class="val val-r">${nRisco}</div></div>
  <div class="card"><div class="lbl">Alerta</div><div class="val val-a">${nAlerta}</div></div>
  <div class="card"><div class="lbl">OK</div><div class="val val-g">${nOk}</div></div>
  <div class="card"><div class="lbl">Maior LIRAa</div><div class="val val-r">${regioes[0].liraa}%</div></div>
`;

const tbody = document.getElementById("tbody");
regioes.forEach((r, i) => {
  const cls = r.sit === "RISCO" ? "b-r" : r.sit === "ALERTA" ? "b-a" : "b-g";
  tbody.innerHTML += `
    <tr>
      <td class="num">${i + 1}</td>
      <td>${r.nome}</td>
      <td class="num">${r.liraa}%</td>
      <td class="num">${r.taxa}</td>
      <td><span class="badge ${cls}">${r.sit}</span></td>
    </tr>`;
});

const divAlertas = document.getElementById("alertas");
regioes.forEach(r => {
  if (r.sit === "RISCO") {
    divAlertas.innerHTML += `
      <div class="alert-item alert-r">
        <strong>Emergência — ${r.nome}</strong>
        <span>LIRAa ${r.liraa}% · ${r.taxa}/100k · Ação imediata</span>
      </div>`;
  } else if (r.sit === "ALERTA") {
    divAlertas.innerHTML += `
      <div class="alert-item alert-a">
        <strong>Atenção — ${r.nome}</strong>
        <span>LIRAa ${r.liraa}% · ${r.taxa}/100k · Intensificar controle</span>
      </div>`;
  }
});
