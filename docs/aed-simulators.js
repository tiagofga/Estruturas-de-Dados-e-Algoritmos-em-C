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
  function mountAlgorithms(root) {
    const search = root.dataset.simulator === "search";
    const advanced = root.dataset.simulator === "merge" || root.dataset.simulator === "quick";
    const make = (tag, text) => { const e=document.createElement(tag); if(text!==undefined)e.textContent=text; return e; };
    const label=make("label","Vetor (até 12 inteiros separados por vírgula): ");
    const input=make("input"); input.type="text"; input.value=search?"1,3,5,7,9,11,13,15":"5,2,4,1"; input.style.width="100%"; label.append(input);
    const choice=make("select"); choice.setAttribute("aria-label","Algoritmo");
    for(const name of search?["Linear","Binária"]:advanced?[root.dataset.simulator==="merge"?"Merge":"Quick"]:["Bubble","Selection","Insertion"]){const o=make("option",name);o.value=name;choice.append(o);}
    const keyLabel=make("label","Chave: "), key=make("input");key.type="number";key.value="15";keyLabel.append(key);
    const visual=make("div");visual.className="aed-sim-cells";
    const status=make("p");status.setAttribute("aria-live","polite");
    const controls=make("div");controls.className="aed-sim-controls";
    const prev=make("button","Anterior"),next=make("button","Avançar"),reset=make("button","Reiniciar");
    for(const b of [prev,next,reset]){b.type="button";controls.append(b);}
    root.append(label,choice);if(search)root.append(keyLabel);root.append(visual,status,controls);
    let frames=[],index=0;
    function build(){
      index=0;frames=[];
      const parts=input.value.split(",").map(x=>x.trim()),a=parts.map(Number);
      if(a.length>12||parts.some((x,i)=>!/^[-+]?\d+$/.test(x)||!Number.isSafeInteger(a[i])||Math.abs(a[i])>999)){status.textContent="Informe de 1 a 12 inteiros entre -999 e 999.";render();return;}
      let comparisons=0,writes=0;
      const snap=(msg,active=[],held=null)=>frames.push({a:[...a],msg,active,held,comparisons,writes});
      snap("Estado inicial.");
      if(search){
        const x=Number(key.value);
        if(key.value.trim()===""||!Number.isSafeInteger(x)){frames=[];status.textContent="Informe uma chave inteira.";render();return;}
        if(choice.value==="Binária"&&a.some((v,i)=>i>0&&a[i-1]>v)){frames=[];status.textContent="Busca binária exige vetor ordenado.";render();return;}
        let lo=0,hi=a.length,found=-1;
        while(lo<hi){const m=choice.value==="Linear"?lo:lo+Math.floor((hi-lo)/2);comparisons++;snap("Inspecionar índice "+m+"; intervalo ["+lo+","+hi+").",[m]);if(a[m]===x){found=m;break;}if(choice.value==="Linear"||a[m]<x)lo=m+1;else hi=m;}
        snap(found<0?"Chave ausente.":"Encontrado no índice "+found+".",found<0?[]:[found]);
      }else if(choice.value==="Merge"){
        function merge(lo,hi){
          if(hi-lo<2)return;
          const m=lo+Math.floor((hi-lo)/2);
          snap("Dividir ["+lo+","+hi+") em "+m+".",Array.from({length:hi-lo},(_,i)=>lo+i));
          merge(lo,m);merge(m,hi);
          let i=lo,j=m;const tmp=[];
          while(i<m&&j<hi){comparisons++;snap("Comparar cabeças; buffer: ["+tmp.join(", ")+"]",[i,j]);tmp.push(a[i]<=a[j]?a[i++]:a[j++]);}
          while(i<m)tmp.push(a[i++]);while(j<hi)tmp.push(a[j++]);
          snap("Buffer ordenado: ["+tmp.join(", ")+"]");
          tmp.forEach((v,k)=>{a[lo+k]=v;writes++;snap("Copiar buffer para vetor.",[lo+k]);});
        }
        merge(0,a.length);
      }else if(choice.value==="Quick"){
        function quick(lo,hi){
          while(hi-lo>1){
            const p=a[lo+Math.floor((hi-lo)/2)];let lt=lo,i=lo,gt=hi;
            const state=()=> "Pivô "+p+" | lt="+lt+" i="+i+" gt="+gt;
            const swap=(x,y)=>{if(x!==y){[a[x],a[y]]=[a[y],a[x]];writes+=2;}};
            while(i<gt){comparisons++;snap("Classificar elemento. "+state(),[i]);if(a[i]<p){swap(lt,i);lt++;i++;}else{comparisons++;if(a[i]>p){gt--;swap(i,gt);}else i++;}snap("Regiões atualizadas. "+state());}
            snap("Partição concluída. "+state(),Array.from({length:gt-lt},(_,k)=>lt+k));
            if(lt-lo<hi-gt){quick(lo,lt);lo=gt;}else{quick(gt,hi);hi=lt;}
          }
        }
        quick(0,a.length);
      }else if(choice.value==="Bubble"){
        for(let end=a.length;end>1;end--){let changed=false;for(let j=1;j<end;j++){comparisons++;snap("Comparar vizinhos.",[j-1,j]);if(a[j-1]>a[j]){[a[j-1],a[j]]=[a[j],a[j-1]];writes+=2;changed=true;snap("Trocar vizinhos.",[j-1,j]);}}if(!changed)break;}
      }else if(choice.value==="Selection"){
        for(let i=0;i<a.length;i++){let m=i;for(let j=i+1;j<a.length;j++){comparisons++;snap("Comparar candidato ao mínimo.",[m,j]);if(a[j]<a[m])m=j;}if(m!==i){[a[i],a[m]]=[a[m],a[i]];writes+=2;snap("Posicionar mínimo.",[i,m]);}}
      }else{
        for(let i=1;i<a.length;i++){const x=a[i];let j=i;snap("Guardar chave "+x+".",[i],x);while(j>0){comparisons++;snap("Comparar com chave "+x+".",[j-1],x);if(a[j-1]<=x)break;a[j]=a[j-1];writes++;j--;snap("Deslocar elemento; chave preservada.",[j,j+1],x);}a[j]=x;writes++;snap("Inserir chave.",[j]);}
      }
      if(!search)snap("Ordenação concluída.");render();
    }
    function render(){visual.replaceChildren();prev.disabled=index===0;next.disabled=index>=frames.length-1;if(!frames.length)return;const f=frames[index];f.a.forEach((v,i)=>{const e=make("span","["+i+"] "+v);if(f.active.includes(i)){e.style.fontWeight="bold";e.style.outline="2px solid currentColor";}visual.append(e);});status.textContent="Etapa "+(index+1)+"/"+frames.length+": "+f.msg+" | "+(search?"Inspeções: ":"Comparações: ")+f.comparisons+(search?"":" | Escritas no vetor: "+f.writes)+(f.held===null?"":" | Chave temporária: "+f.held);}
    prev.addEventListener("click",()=>{if(index>0)index--;render();});next.addEventListener("click",()=>{if(index<frames.length-1)index++;render();});reset.addEventListener("click",build);input.addEventListener("input",build);choice.addEventListener("change",build);key.addEventListener("input",build);build();
  }
  function mountExtra(root) {
    const type=root.dataset.simulator;
    const make=(tag,text)=>{const e=document.createElement(tag);if(text!==undefined)e.textContent=text;return e;};
    const visual=make("div");visual.className="aed-sim-cells";
    const status=make("p");status.setAttribute("aria-live","polite");
    const controls=make("div");controls.className="aed-sim-controls";
    const fields=make("div");fields.className="aed-sim-controls";
    root.append(fields,visual,status,controls);
    function button(text,fn){const b=make("button",text);b.type="button";b.addEventListener("click",fn);controls.append(b);return b;}
    function number(label,value,min,max){const l=make("label",label+" ");const e=make("input");e.type="number";e.value=String(value);e.min=String(min);e.max=String(max);e.step="1";l.append(e);fields.append(l);return e;}
    function read(e){const n=Number(e.value);return e.value.trim()!==""&&Number.isInteger(n)&&n>=Number(e.min)&&n<=Number(e.max)?n:null;}
    function show(cells,msg){visual.replaceChildren();for(const c of cells)visual.append(make("span",String(c)));status.textContent=msg;}
    if(type==="compile"){
      const missing=make("input");missing.type="checkbox";const l=make("label","Omitir util.o na ligação ");l.append(missing);fields.append(l);
      let i=0;
      const stages=[["main.c","util.c"],["main.i","util.i"],["main.s","util.s"],["main.o","util.o"],["programa"],["execução"]];
      const messages=["Código-fonte e interfaces.","Pré-processamento: expansão de diretivas.","Compilação: tradução para assembly.","Montagem: arquivos objeto.","Ligação: resolução de símbolos.","Carregamento e execução."];
      function render(){const fail=missing.checked&&i===4;show(fail?["main.o","símbolo não resolvido"]:stages[i],fail?"Falha de ligação: util.o ausente.":messages[i]);prev.disabled=i===0;next.disabled=i===5||fail;}
      const prev=button("Anterior",()=>{i--;render();}),next=button("Avançar",()=>{i++;render();});button("Reiniciar",()=>{i=0;render();});missing.addEventListener("change",()=>{i=0;render();});render();return;
    }
    if(type==="adt"){
      let n=0;const limit=3;const reveal=make("input");reveal.type="checkbox";const l=make("label","Exibir representação interna ");l.append(reveal);fields.append(l);
      function render(msg){show(reveal.checked?["struct Contador","valor = "+n,"limite = "+limit]:["Contador opaco","consulta = "+n],msg+" | Invariante: 0 <= valor <= "+limit);}
      button("Incrementar",()=>{if(n===limit)render("Falha: limite atingido; estado preservado.");else{n++;render("Sucesso.");}});button("Decrementar",()=>{if(!n)render("Falha: limite inferior; estado preservado.");else{n--;render("Sucesso.");}});button("Reiniciar",()=>{n=0;render("Estado inicial.");});reveal.addEventListener("change",()=>render("Representação alterada apenas na visualização."));render("Estado inicial.");return;
    }
    if(type==="growth"){
      const n=number("Tamanho n",16,2,128);
      function render(){const x=read(n);if(x===null){show([],"Informe n entre 2 e 128.");return;}const values=[["1",1],["log2(n)",Math.log2(x)],["n",x],["n log2(n)",x*Math.log2(x)],["n²",x*x]];show([],"Contagens teóricas; barras em escala logarítmica para comparação.");for(const [label,v] of values){const row=make("div");row.style.width="100%";row.append(make("div",label+" = "+Number(v.toFixed(2))));const bar=make("div");bar.style.height="10px";bar.style.width=(100*Math.log1p(v)/Math.log1p(x*x))+"%";bar.style.background="currentColor";row.append(bar);visual.append(row);}}
      n.addEventListener("input",render);button("Reiniciar",()=>{n.value="16";render();});render();return;
    }
    if(type==="integration"){
      const n=number("Registros",16,1,128),q=number("Consultas",10,1,1000);
      function render(){const a=read(n),b=read(q);if(a===null||b===null){show([],"Informe valores dentro dos limites.");return;}const levels=Math.ceil(Math.log2(a)),binary=Math.floor(Math.log2(a))+1;show(["Linear: "+a*b,"Ordenar + binária: até "+(a*levels+b*binary)],"Limites didáticos de comparações de chaves: consultas no pior caso; preparação por Merge Sort limitada por n × ceil(log2(n)). Não são tempos medidos.");}
      n.addEventListener("input",render);q.addEventListener("input",render);button("Reiniciar",()=>{n.value="16";q.value="10";render();});render();return;
    }
    let values=[10,20,30],cap=4, cursor=0;
    const pos=number("Índice",1,0,12),val=number("Valor",15,-999,999);
    function render(msg){
      const cells=[];
      if(type==="vector"){for(let i=0;i<cap;i++)cells.push("["+i+"] "+(i<values.length?values[i]:"vazio"));}
      else{values.forEach((v,i)=>{cells.push((type==="circular"&&i===cursor?"atual: ":"")+v);if(i<values.length-1)cells.push(type==="circular"?"↔":"→");});if(values.length)cells.push(type==="circular"?"↔ início":"→ NULL");else cells.push("NULL");}
      show(cells,msg+" | n="+values.length+(type==="vector"?" | capacidade="+cap:""));
    }
    button("Inserir",()=>{const i=read(pos),v=read(val);if(i===null||v===null||i>values.length||values.length>=12){render("Inserção rejeitada.");return;}let msg="Inserido no índice "+i+".";if(type==="vector"){const moves=values.length-i;if(values.length===cap){cap*=2;msg+=" Crescimento: cópia conceitual de "+values.length+" elementos.";}msg+=" Deslocamentos: "+moves;}else msg+=" Localização por índice: "+i+" avanços; religação local.";values.splice(i,0,v);cursor=0;render(msg);});
    button("Remover",()=>{const i=read(pos);if(i===null||i>=values.length){render("Remoção rejeitada.");return;}const moves=values.length-i-1,v=values.splice(i,1)[0];cursor=0;render("Removido "+v+"."+(type==="vector"?" Deslocamentos: "+moves:" Elos vizinhos atualizados."));});
    if(type==="circular"){button("Próximo",()=>{if(values.length)cursor=(cursor+1)%values.length;render("Percurso circular.");});button("Anterior",()=>{if(values.length)cursor=(cursor+values.length-1)%values.length;render("Percurso reverso.");});}
    button("Reiniciar",()=>{values=[10,20,30];cap=4;cursor=0;render("Estado inicial.");});render("Estado inicial.");
  }
  document.addEventListener("DOMContentLoaded",()=>document.querySelectorAll(".aed-simulator").forEach(root => ["compile", "adt", "growth", "vector", "linked", "circular", "integration"].includes(root.dataset.simulator) ? mountExtra(root) : ["search", "sort", "merge", "quick"].includes(root.dataset.simulator) ? mountAlgorithms(root) : ["stack", "queue"].includes(root.dataset.simulator) ? mountLinear(root) : mount(root)));
})();
