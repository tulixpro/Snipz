# Coastal asset import manifest

These are the first three concrete model candidates for the coastal-city prototype. The source pages state CC0 licensing. The model files have NOT been downloaded into this repository or imported into the game yet.

| Role | Candidate | Source | Format / notes |
|---|---|---|---|
| Boat | Speedboat | https://tevy.dev/models/speedboat | GLB; CC0 1.0; three LOD variants are listed by the source |
| Sports car | Cyberpunk Sports Car | https://mint.gg/free-3d-models/cyberpunk-sports-car | GLB; CC0 1.0; inspect scale and materials before use |
| Construction | Construction Site | https://grab3d.com/de/models/city/construction-site/ | GLB; CC0 1.0; full and lightweight variants are listed |

## Required import steps

1. Download each GLB from its source page and preserve the source/license record.
2. Inspect the GLB in a viewer and verify embedded textures, scale, axis orientation and mesh count.
3. Add optimized LODs and collision proxies where needed.
4. Copy the files into the game's asset directory and add a manifest entry with relative path, source and license.
5. Load the GLBs through the native runtime and verify materials and transforms in a Windows build.
6. Connect the speedboat to water/boat movement, the sports car to vehicle handling, and construction assets to staged construction state.

A model being listed here does not mean it is present in the executable. The current procedural coastal art module is separate from these external GLB assets.
