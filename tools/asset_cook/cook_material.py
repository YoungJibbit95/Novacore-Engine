"""Generate Vulkan GLSL and compile one MaterialX material into an offline shader archive."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
from zipfile import ZipFile, ZipInfo

import MaterialX as mx
from MaterialX import PyMaterialXGenGlsl as glsl
from MaterialX import PyMaterialXGenShader as gen


def cook(source, material_name, destination, glslc):
    if source.resolve() == destination.resolve():
        raise ValueError("Source and destination must differ")
    if mx.getVersionString() != "1.39.5":
        raise ValueError("This shader recipe requires MaterialX 1.39.5")
    search = mx.getDefaultDataSearchPath()
    search.append(str(source.resolve().parent))
    library = mx.createDocument()
    mx.loadLibraries(mx.getDefaultDataLibraryFolders(), search, library)
    graph = mx.createDocument()
    mx.readFromXmlFile(graph, str(source), search)
    graph.setDataLibrary(library)
    valid, message = graph.validate()
    if not valid:
        raise ValueError(message)
    materials = {e.getNamePath(): e for e in gen.findRenderableElements(graph)}
    if material_name not in materials:
        raise ValueError(f"No renderable material named {material_name!r}")
    generator = glsl.VkShaderGenerator.create()
    context = gen.GenContext(generator)
    context.registerSourceCodeSearchPath(search)
    generator.registerTypeDefs(graph)
    shader = generator.generate("novacore_material", materials[material_name], context)
    with TemporaryDirectory(dir=destination.parent) as stage:
        archive = Path(stage) / "shader.zip"
        with ZipFile(archive, "w") as output:
            for suffix, shader_stage in (("vert", gen.VERTEX_STAGE), ("frag", gen.PIXEL_STAGE)):
                src = Path(stage) / ("material." + suffix)
                binary = src.with_suffix("." + suffix + ".spv")
                src.write_bytes(shader.getSourceCode(shader_stage).encode("utf-8"))
                subprocess.run([glslc, "--target-env=vulkan1.1", src, "-o", binary], check=True)
                for member in (src, binary):
                    output.writestr(ZipInfo(member.name), member.read_bytes())
        archive.replace(destination)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("material_name")
    parser.add_argument("destination", type=Path)
    parser.add_argument("--glslc", default="glslc")
    args = parser.parse_args()
    cook(args.source, args.material_name, args.destination, args.glslc)
