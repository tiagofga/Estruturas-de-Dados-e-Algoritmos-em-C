"""Publica as listas de exercicios sem duplicar os arquivos Markdown."""

from pathlib import Path

from mkdocs.exceptions import PluginError
from mkdocs.structure.files import File


def on_files(files, config):
    """Expoe exercicios/ como um diretorio virtual dentro de docs/."""
    source = Path(config.config_file_path).resolve().parent / "exercicios"
    if not (source / "README.md").is_file():
        raise PluginError(f"Indice de exercicios nao encontrado: {source / 'README.md'}")

    for path in sorted(source.glob("*.md")):
        uri = f"exercicios/{path.name}"
        if files.get_file_from_path(uri) is not None:
            raise PluginError(
                f"Arquivo duplicado: {uri}. Edite somente o arquivo em exercicios/."
            )
        file = File.generated(config, uri, abs_src_path=str(path))
        # O edit_uri padrao do GitHub aponta para docs/; a fonte esta um nivel acima.
        file.edit_uri = f"../{uri}"
        files.append(file)

    return files
