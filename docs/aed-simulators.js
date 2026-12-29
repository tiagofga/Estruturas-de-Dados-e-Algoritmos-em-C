(() => {
  "use strict";
  function mount(root) {
    const memory = root.dataset.simulator === "memory";
    let index = 0;
    const make = (tag, text) => { const e = document.createElement(tag); if (text !== undefined) e.textContent = text; return e; };
    const label = make("label", memory ? "Valor a armazenar: " : "Argumento do fatorial (0 a 8): ");
    const input = make("input"); input.type = "number"; input.min = memory ? "-999" : "0"; input.max = memory ? "999" : "8"; input.step = "1"; input.value = memory ? "7" : "4"; label.append(input);
    const status = make("p"); status.setAttribute("aria-live", "polite");
    const visual = make("div"); visual.className = "aed-sim-cells";
    const controls = make("div"); controls.className = "aed-sim-controls";
    const prev = make("button", "Anterior"), next = make("button", "Avançar"), reset = make("button", "Reiniciar");
    for (const b of [prev,next,reset]) { b.type = "button"; controls.append(b); }
    root.append(label,visual,status,controls);
    function states() {
      const n = Math.max(Number(input.min), Math.min(Number(input.max), Math.trunc(Number(input.value) || 0)));
      if (memory) return [
        {cells:["p = NULL"],msg:"Nenhum bloco alocado."},
        {cells:["p → bloco A","0","0","0"],msg:"calloc: três elementos inicializados."},
        {cells:["p → bloco A","0","0",String(n)],msg:"Escrita em p[2]."},
        {cells:["p → bloco B","0","0",String(n),"?","?"],msg:"realloc bem-sucedido: bloco pode mudar; novos elementos não inicializados."},
        {cells:["p → bloco B","0","0",String(n),"0","0"],msg:"Inicialização da área nova."},
        {cells:["p = NULL"],msg:"free(p); p = NULL. O bloco não pode mais ser acessado."}
      ];
      const a=[]; let stack=[];
      for(let k=n;k>=0;k--){stack.push(k);a.push({cells:stack.map(x=>"fat("+x+")"),msg:k===0?"Caso base: retorna 1.":"Chamada fat("+k+"), aguarda retorno."});}
      let result=1;
      for(let k=0;k<=n;k++){stack.pop();if(k>0)result*=k;a.push({cells:stack.map(x=>"fat("+x+")"),msg:"Retorno de fat("+k+"): "+result});}
      return a;
    }
    function render() {
      const a=states(); index=Math.min(index,a.length-1); const s=a[index]; visual.replaceChildren();
      for(const cell of s.cells) visual.append(make("span",cell));
      status.textContent="Etapa "+(index+1)+"/"+a.length+": "+s.msg;
      prev.disabled=index===0;next.disabled=index===a.length-1;
    }
    prev.addEventListener("click",()=>{index--;render();});next.addEventListener("click",()=>{index++;render();});reset.addEventListener("click",()=>{index=0;render();});input.addEventListener("input",()=>{index=0;render();});render();
  }
  document.addEventListener("DOMContentLoaded",()=>document.querySelectorAll(".aed-simulator").forEach(mount));
})();
