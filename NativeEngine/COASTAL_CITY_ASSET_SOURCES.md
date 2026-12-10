# Coastal City – construction, trailer and street asset sources

The following source pages advertise CC0 1.0 models. Confirm the individual model's license and download terms again before bundling it. Source discovery is not the same as downloading or integrating a model.

## Construction machinery
- Tracked excavator, 23,306 triangles, 2.6 MB, 3 LODs, moving boom/stick/bucket/tracks: https://tevy.dev/models/excavator
- Compact tracked excavator, GLB with materials, CC0: https://www.innerscene.com/tools/library/3d-parts/compact-tracked-excavator-76c41cd5
- Mini excavator, GLB with materials, CC0: https://www.innerscene.com/tools/library/3d-parts/mini-excavator-1-7-t-69b4079c
- Construction equipment collection (excavators, bulldozers, loaders, graders, rollers, cranes): https://mint.gg/free-3d-models/collection/construction-equipment
- Construction-site props (scaffolding, cones, barriers, pallets, bricks and equipment): https://mint.gg/free-3d-models/collection/construction-site-assets
- Complete construction-site scene with crane, excavator, mixer and excavation: https://grab3d.com/models/city/construction-site/

## Trailers and transport
- Flatbed car transporter trailer, GLB, real-world dimensions, CC0: https://www.innerscene.com/tools/library/3d-parts/flatbed-car-transporter-trailer-98082a62
- Work and utility vehicle collection (tow trucks, vans, trucks and machinery): https://mint.gg/free-3d-models/collection/work-and-utility-vehicles

## City and street dressing
- Realistic street props: https://mint.gg/free-3d-models/style/realistic/street-props
- Urban street and city assets: https://mint.gg/free-3d-models/collection/urban-street-and-city-assets
- Public-domain low-poly city kit (roads, buildings, parks, trees and props): https://github.com/kayquer/kit-cidade-lowpoly

## Current code in this branch
- `CoastalCityExpansion.hpp`: initial coastal setting, water, promenade, skyline, boats and simple staged construction visual.
- `CoastalCityDetails.hpp`: procedural placeholder shapes for excavator, dump trailer, construction truck, trees, benches, street lamps, road-edge props, buildings and a scalable road grid.

## Not yet completed
- The external GLB files have not been downloaded or committed.
- These new header modules are not yet called from `main.cpp`.
- The road grid and props are a procedural visual blockout, not a fully navigable, streamed open world.
- Trailer coupling, vehicle physics, excavator hydraulic controls, worker AI, construction persistence, NPC accessibility navigation and save/load still need implementation.
- No new Windows executable has been built or verified from these changes.
