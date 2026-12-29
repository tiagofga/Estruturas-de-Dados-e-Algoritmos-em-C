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
  function mountLinear(root) {
    const stack = root.dataset.simulator === "stack", cap = 4;
    let values = Array(cap).fill(null), start = 0, count = 0;
    const make = (tag, text) => { const e = document.createElement(tag); if (text !== undefined) e.textContent = text; return e; };
    const label = make("label", "Valor: ");
    const input = make("input"); input.type = "number"; input.min = "-999"; input.max = "999"; input.step = "1"; input.value = "10"; label.append(input);
    const visual = make("div"); visual.className = "aed-sim-cells";
    const status = make("p"); status.setAttribute("aria-live", "polite");
    const controls = make("div"); controls.className = "aed-sim-controls";
    const insert = make("button", stack ? "Push" : "Enqueue"), remove = make("button", stack ? "Pop" : "Dequeue"), reset = make("button", "Reiniciar");
    for (const b of [insert, remove, reset]) { b.type = "button"; controls.append(b); }
    root.append(label, visual, status, controls);
    function render(msg) {
      visual.replaceChildren();
      values.forEach((v,i)=>visual.append(make("span", "["+i+"] "+(v===null?"vazio":v))));
      const logical = Array.from({length:count},(_,i)=>values[(start+i)%cap]);
      status.textContent = msg+" | Ordem lógica: ["+logical.join(", ")+"] | n="+count+"/"+cap+(stack?" | topo="+(count?count-1:"nenhum"):" | início="+start+" | próxima inserção="+((start+count)%cap));
    }
    insert.addEventListener("click",()=>{
      if(count===cap){render("Estrutura cheia: inserção rejeitada.");return;}
      const v=Number(input.value);
      if(input.value.trim()===""||!Number.isInteger(v)||v<-999||v>999){render("Informe um inteiro entre -999 e 999.");return;}
      values[(start+count)%cap]=v;count++;render("Inserido: "+v);
    });
    remove.addEventListener("click",()=>{
      if(!count){render("Estrutura vazia: remoção rejeitada.");return;}
      const i=stack?count-1:start,v=values[i];values[i]=null;count--;if(!stack)start=(start+1)%cap;render("Removido: "+v);
    });
    reset.addEventListener("click",()=>{values=Array(cap).fill(null);start=0;count=0;render("Reiniciado.");});
    render("Estrutura vazia.");
  }
  document.addEventListener("DOMContentLoaded",()=>document.querySelectorAll(".aed-simulator").forEach(root => ["stack", "queue"].includes(root.dataset.simulator) ? mountLinear(root) : mount(root)));
})();
