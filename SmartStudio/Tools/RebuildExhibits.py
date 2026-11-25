"""Refresh authored scene records in the open SmartStudio Unreal Editor project."""
from pathlib import Path
import json
import re
import runpy
import unreal as u

project_dir=Path(u.Paths.project_dir()).resolve()
source=project_dir/'Works'
if not source.exists():
    source=project_dir.parent  # publishing workspace layout
E=u.EditorAssetLibrary
rows=runpy.run_path(str(project_dir/'Tools/SceneCatalog.py'))['gather'](source)
indices={r['key']:i for i,r in enumerate(rows)}
if len(rows)!=len(indices):raise ValueError('Duplicate row keys')
files=sorted({row[k] for row in rows for k in ('visual','sound') if row.get(k)})
for row in rows:
    choices=[dest for _,dest in row['actions']]
    if 'auto' in row:
        if row['auto'][0]<=0:raise ValueError(row['key'])
        choices.append(row['auto'][1])
    for dest in choices:
        if dest not in indices:raise ValueError(row['key']+' → '+dest)
for file in files:
    if not (source/file).is_file():raise FileNotFoundError(source/file)
tasks=[]
media={}
for file in files:
    f=Path(file)
    dest='/Game/Studio/Media/'+f.parts[0]
    name=re.sub('[^A-Za-z0-9_]','_',f.stem)
    asset_path=dest+'/'+name
    if asset_path in media.values():raise ValueError('Media name collision: '+asset_path)
    media[file]=asset_path
    job=u.AssetImportTask()
    job.filename=str(source/file);job.destination_path=dest;job.destination_name=name
    job.automated=True;job.save=True;job.replace_existing=True;job.replace_existing_settings=False
    if file.endswith('.png'):job.factory=u.TextureFactory()
    tasks.append(job)
u.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
for file,path in media.items():
    obj=E.load_asset(path)
    if obj is None:raise RuntimeError('Missing imported asset: '+file)
    if isinstance(obj,u.Texture2D):
        obj.modify()
        obj.set_editor_property('compression_settings',u.TextureCompressionSettings.TC_EDITOR_ICON)
        obj.set_editor_property('mip_gen_settings',u.TextureMipGenSettings.TMGS_NO_MIPMAPS)
        obj.set_editor_property('lod_group',u.TextureGroup.TEXTUREGROUP_UI)
        E.save_loaded_asset(obj,False)
    media[file]=obj
fields=dict(Keys=['STUDIO|'+r['key'] for r in rows],Projects=[r['project'] for r in rows],Titles=[r['title'] for r in rows],Bodies=[r['body'] for r in rows],Plates=[media[r['visual']] for r in rows],Cues=[media.get(r.get('sound')) for r in rows],Durations=[r.get('auto',[0])[0] for r in rows],AutoNext=[indices[r['auto'][1]] if r.get('auto') else -1 for r in rows])
for i in range(4):
    fields['Labels'+str(i+1)]=[str(i+1)+'   '+r['actions'][i][0] if len(r['actions'])>i else '' for r in rows]
    fields['Next'+str(i+1)]=[indices[r['actions'][i][1]] if len(r['actions'])>i else -1 for r in rows]
bp=E.load_asset('/Game/Studio/WBP_Studio');default=u.get_default_object(bp.generated_class())
default.modify()
for k,values in fields.items():default.set_editor_property(k,values)
if not E.save_loaded_asset(bp,False):raise RuntimeError('Could not save WBP_Studio')
(project_dir/'Tools/catalog.json').write_text(json.dumps(rows,ensure_ascii=False,indent=2),encoding='utf-8')
u.log('STUDIO imported '+str(len(rows))+' scenes and '+str(len(files))+' media assets')

