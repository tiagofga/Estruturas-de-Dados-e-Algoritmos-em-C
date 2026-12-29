"""Browser smoke test of the actual MkDocs Mermaid renderer and weekly SVGs."""
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from threading import Thread
from playwright.sync_api import sync_playwright

site = Path(__file__).resolve().parents[1] / "site"
missing = [
    f"{semester}/aulas/semana-{week:02}/index.html"
    for semester in ("aed-i", "aed-ii")
    for week in range(1, 16)
    if not (site / semester / "aulas" / f"semana-{week:02}" / "index.html").is_file()
]
if missing:
    raise SystemExit(
        f"Site incompleto: {len(missing)} páginas ausentes. "
        "Execute bash scripts/build-site.sh antes dos testes."
    )

server = ThreadingHTTPServer(("127.0.0.1", 0),
    partial(SimpleHTTPRequestHandler, directory=str(site)))
Thread(target=server.serve_forever, daemon=True).start()
errors = []
try:
    with sync_playwright() as p:
        browser = p.chromium.launch()
        for width, theme in ((390, "light"), (390, "dark"), (1280, "light"), (1280, "dark")):
            page = browser.new_page(viewport={"width": width, "height": 900}, color_scheme=theme)
            for semester in ("aed-i", "aed-ii"):
                for week in range(1, 16):
                    route = f"{semester}/aulas/semana-{week:02}/"
                    try:
                        response = page.goto(f"http://127.0.0.1:{server.server_port}/{route}",
                                             wait_until="domcontentloaded", timeout=30000)
                        assert response and response.ok, "page unavailable"
                        assert page.locator("html").get_attribute("data-theme") == theme
                        assert page.locator(".aed-controls a").count() == 2
                        page.locator("figure.mermaid-diagram svg").wait_for(timeout=20000)
                        assert page.locator("figure.mermaid-diagram svg").count() == 1
                        assert page.locator("figure.mermaid-diagram").get_attribute("data-theme") == theme
                        assert page.locator("pre > code.language-mermaid").count() == 0
                        image = page.locator('img[src*="assets/images/"][src$=".svg"]')
                        assert image.count() == 1, "expected one teaching SVG"
                        image.scroll_into_view_if_needed()
                        page.wait_for_function("""() => [...document.querySelectorAll(
                            'img[src*="assets/images/"][src$=".svg"]')]
                            .every(i => i.complete && i.naturalWidth > 0)""", timeout=10000)
                        assert page.evaluate("document.documentElement.scrollWidth <= innerWidth + 2"), "page overflow"
                        print(f"PASS {width}px {theme} {route}", flush=True)
                    except Exception as exc:
                        errors.append(f"{width}px {theme} {route}: {exc}")
                        print(errors[-1], flush=True)
            try:
                page.locator(".aed-theme-toggle").click()
                other = "dark" if theme == "light" else "light"
                page.wait_for_function("(theme) => document.querySelector('figure.mermaid-diagram')?.dataset.theme === theme", arg=other)
                page.reload(wait_until="domcontentloaded")
                assert page.locator("html").get_attribute("data-theme") == other
                page.locator(".aed-controls a").filter(has_text="EN").click()
                assert page.locator("html").get_attribute("lang") == "en"
                assert page.locator("html").get_attribute("data-theme") == other
                page.locator(".aed-controls a").filter(has_text="PT").click()
                assert page.locator("html").get_attribute("lang") == "pt-BR"
            except Exception as exc:
                errors.append(f"{width}px {theme} controls: {exc}")
                print(errors[-1], flush=True)
            page.close()
        browser.close()
finally:
    server.shutdown()
    server.server_close()
print(f"{124-len(errors)}/124 browser checks passed")
raise SystemExit(bool(errors))
