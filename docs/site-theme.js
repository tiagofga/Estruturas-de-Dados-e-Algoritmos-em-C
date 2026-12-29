/* Global theme and language navigation. No external runtime. */
(() => {
    "use strict";
    const root = document.documentElement;
    const media = matchMedia("(prefers-color-scheme: dark)");
    const key = "aed-theme";
    function saved() { try { return localStorage.getItem(key); } catch { return null; } }
    function apply(value) {
        root.dataset.theme = value === "dark" ? "dark" : "light";
        document.dispatchEvent(new Event("aed-theme-change"));
    }
    apply(saved() || (media.matches ? "dark" : "light"));
    media.addEventListener("change", e => { if (!saved()) apply(e.matches ? "dark" : "light"); });
    function mount() {
        const content = document.querySelector(".rst-content");
        if (!content) return;
        const base = new URL(".", document.currentScript?.src || scriptUrl);
        const en = new URL("en/", base);
        const english = location.pathname.startsWith(en.pathname);
        root.lang = english ? "en" : "pt-BR";
        const bar = document.createElement("nav");
        bar.className = "aed-controls";
        bar.setAttribute("aria-label", english ? "Language and appearance" : "Idioma e aparência");
        for (const [label, href, active] of [["PT",base,!english],["EN",en,english]]) {
            const a = document.createElement("a");
            a.href = href.href; a.textContent = label;
            a.lang = label === "PT" ? "pt-BR" : "en";
            a.title = label === "PT" ? "Página inicial em português" : "English home page";
            if (active) a.setAttribute("aria-current","page");
            bar.append(a);
        }
        const button = document.createElement("button");
        button.type = "button"; button.className = "aed-theme-toggle";
        function sync() {
            const dark = root.dataset.theme === "dark";
            button.textContent = dark ? "☀" : "☾";
            button.setAttribute("aria-label", english ? "Dark mode" : "Modo escuro");
            button.setAttribute("aria-pressed", String(dark));
            button.title = english ? (dark ? "Switch to light mode" : "Switch to dark mode") : (dark ? "Ativar modo claro" : "Ativar modo escuro");
        }
        button.addEventListener("click", () => {
            const next = root.dataset.theme === "dark" ? "light" : "dark";
            try { localStorage.setItem(key,next); } catch {}
            apply(next);
        });
        document.addEventListener("aed-theme-change", sync);
        sync(); bar.append(button); content.prepend(bar);
    }
    const scriptUrl = document.currentScript.src;
    if (document.readyState === "loading") document.addEventListener("DOMContentLoaded",mount,{once:true});
    else mount();
})();
