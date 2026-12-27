/* Renderiza apenas as páginas que contêm blocos Mermaid.
 * A versão e a integridade do pacote são fixadas; sem rede, o Markdown
 * continua legível como código, sem ocultar o conteúdo da página.
 */
(() => {
    "use strict";

    const url = "https://cdn.jsdelivr.net/npm/mermaid@11.12.2/dist/mermaid.min.js";
    const integrity = "sha384-1ggI9FC3CkghppRD/XCR4aD+jp4DxwXlJIW0wxhyTLNKuiZEW3c4BwcjKXl0iVAJ";

    function loadMermaid() {
        return new Promise((resolve, reject) => {
            const script = document.createElement("script");
            script.src = url;
            script.integrity = integrity;
            script.crossOrigin = "anonymous";
            script.referrerPolicy = "no-referrer";
            script.onload = () => resolve(window.mermaid);
            script.onerror = () => reject(new Error("Mermaid indisponível"));
            document.head.appendChild(script);
        });
    }

    async function renderDiagrams() {
        const blocks = [...document.querySelectorAll("pre > code.language-mermaid")];
        if (blocks.length === 0) return;

        try {
            const mermaid = await loadMermaid();
            mermaid.initialize({
                startOnLoad: false,
                securityLevel: "strict",
                theme: "neutral",
                flowchart: { htmlLabels: false, useMaxWidth: false, nodeSpacing: 24, rankSpacing: 24, padding: 8 },
                suppressErrorRendering: true
            });

            for (const [index, block] of blocks.entries()) {
                try {
                    const { svg } = await mermaid.render(`aed-diagram-${index}`, block.textContent);
                    const figure = document.createElement("figure");
                    figure.className = "mermaid-diagram";
                    figure.tabIndex = 0;
                    figure.innerHTML = svg;
                    block.parentElement.replaceWith(figure);
                } catch (error) {
                    console.warn("Mermaid: diagrama não renderizado", error);
                }
            }
        } catch (error) {
            console.warn("Mermaid: os diagramas permanecem disponíveis como código.", error);
        }
    }

    if (document.readyState === "loading") {
        document.addEventListener("DOMContentLoaded", renderDiagrams, { once: true });
    } else {
        renderDiagrams();
    }
})();
