from compatible.const.const_material import BlendModes, MaterialDomains
from script.mfs.core.me import ME
from script.mfs.func.ui.mfs_ui_main import ui_main


def ui_master() -> None:
	"""マテリアル(UI)"""
	ME.schema_domain(MaterialDomains.UI.name)
	ME.schema_blend(BlendModes.Translucent.name)

	uv = ME.tex_coord(0)
	color, opacity = ui_main(uv)

	ME.output_emissive_color(color)
	ME.output_opacity(opacity)
