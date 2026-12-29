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
        for width in (390, 1280):
            page = browser.new_page(viewport={"width": width, "height": 900})
            for semester in ("aed-i", "aed-ii"):
                for week in range(1, 16):
                    route = f"{semester}/aulas/semana-{week:02}/"
                    try:
                        response = page.goto(f"http://127.0.0.1:{server.server_port}/{route}",
                                             wait_until="domcontentloaded", timeout=30000)
                        assert response and response.ok, "page unavailable"
                        page.locator("figure.mermaid-diagram svg").wait_for(timeout=20000)
                        assert page.locator("figure.mermaid-diagram svg").count() == 1
                        assert page.locator("pre > code.language-mermaid").count() == 0
                        image = page.locator('img[src*="assets/images/"][src$=".svg"]')
                        assert image.count() == 1, "expected one teaching SVG"
                        image.scroll_into_view_if_needed()
                        page.wait_for_function("""() => [...document.querySelectorAll(
                            'img[src*="assets/images/"][src$=".svg"]')]
                            .every(i => i.complete && i.naturalWidth > 0)""", timeout=10000)
                        assert page.evaluate("document.documentElement.scrollWidth <= innerWidth + 2"), "page overflow"
                        print(f"PASS {width}px {route}", flush=True)
                    except Exception as exc:
                        errors.append(f"{width}px {route}: {exc}")
                        print(errors[-1], flush=True)
            page.close()
        browser.close()
finally:
    server.shutdown()
    server.server_close()
print(f"{60-len(errors)}/60 browser checks passed")
raise SystemExit(bool(errors))
