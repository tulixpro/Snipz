# FRANKFURT LIFE – Coastal City Expansion & Asset Plan

Status: design and sourcing plan only. The models listed below have NOT yet been downloaded, imported, wired into gameplay, or tested in the native build.

## Visual direction

Move the fictional setting toward a sunny coastal metropolis with a Vice-City-inspired atmosphere, while keeping original names, architecture, vehicles, logos, and visual identity. Core districts:
- Beachfront, boardwalk, marina and small harbor
- Downtown skyline and high-rise business district
- Neon-lit entertainment strip and hotel district
- Residential neighborhoods, parks and canals
- Industrial port, logistics yards and construction zones
- Hills/outskirts and coastal road

The map should be modular and streamed in districts. A coastal map is a new direction; existing Frankfurt blockout/config is not a finished representation of this world.

## Gameplay and world systems to build

### Boats and water
- Drivable small motorboats, speedboats, water taxis and leisure yachts.
- Water handling, buoyancy approximation, wake/spray effects, docks, mooring points and boat traffic.
- Pedestrian access to piers and a marina.

### Accessibility and pedestrians
- Wheelchair users with appropriate seated character rigs, locomotion/rolling animation, sidewalk and ramp navigation.
- Accessible curb cuts, ramps, lifts and building entrances.
- More pedestrian variety, including different ages, outfits, mobility aids and daily routines.
- NPC animation and navigation must be tested in-game; a model alone is not a working NPC.

### Vehicles
- A larger original vehicle roster: compact cars, sedans, SUVs, vans, buses, taxis, delivery vehicles and several original sports-car silhouettes.
- Avoid real manufacturer logos and copied branded designs unless separately licensed.
- Traffic spawning, parking, doors, lights, wheels, collision and vehicle entry/exit need integration per vehicle.

### Construction and evolving sites
Construction sites should have persistent project state and staged visual changes:
1. Surveying, fencing, signs and ground preparation.
2. Excavation, soil piles and heavy machinery.
3. Foundations and concrete work.
4. Structural frame and scaffolding.
5. Exterior facade, windows and utilities.
6. Finished building, reopened sidewalks and updated surroundings.

Progress should be driven by in-game time or mission milestones and saved with the world. Machinery and workers are visual/gameplay systems, not merely static props.

### Street detail
Road markings, curbs, storm drains, manholes, traffic lights, signs, bus stops, benches, bins, hydrants, street trees, planters, parking meters, roadworks, cones and temporary barriers.

## Potential CC0 model libraries to review

These pages currently describe CC0 1.0 GLB model collections. Verify the individual model page and license metadata before adding any asset to the repository.

- Vehicles and transport (cars, buses, boats and ships): https://mint.gg/free-3d-models/collection/vehicles-and-transport
- Boats, yachts and watercraft: https://mint.gg/free-3d-models/collection/boats-yachts-and-watercraft
- Street vehicles: https://mint.gg/free-3d-models/collection/street-vehicles
- Work and utility vehicles: https://mint.gg/free-3d-models/collection/work-and-utility-vehicles
- Construction equipment and props: https://mint.gg/free-3d-models/collection/construction-site-assets
- Construction models: https://mint.gg/free-3d-models/category/construction
- Full CC0 catalog: https://mint.gg/free-3d-models

The catalog lists realistic, stylized and low-poly variants. Select assets by visual quality, triangle count, file size, texture/material quality, rigging/animation support and license. A collection listing is not proof that every model is suitable for this project.

## Integration checklist

For each chosen model:
- Download the actual GLB and record its source URL and license.
- Inspect scale, orientation, materials, texture embedding and geometry.
- Create collision and LODs where appropriate.
- Add an asset manifest entry and import into the native runtime.
- Add gameplay integration (vehicle physics, pedestrian rig/navigation, construction stage logic).
- Build and run the Windows target, then verify the asset in-game.

## Honest current status

This document is a production plan and source shortlist. It does not mean these models are already in the game. The existing native prototype still uses mostly procedural placeholder geometry; the coastal world, boats, wheelchair NPCs, expanded sports-car fleet and evolving construction sites remain future implementation work.
