# AstroPlus 1.0.0 - implementation roadmap

## Principle
Keep all existing Gamemode Swapper features. AstroPlus is a new navigation layer around them, not a replacement for the player editor.

## Prototype delivered in this branch
- Rebrand the visible mod name to AstroPlus while preserving the original Geode mod ID.
- Add an animated hub with six planet destinations.
- Route Mercury to the original player editor.
- Animate the existing player-editor controls on entry.
- Keep unimplemented destinations clearly labelled as previews.

## Next stages
1. Replace text planets with original, Geometry Dash-styled planet artwork and orbital paths.
2. Implement smooth orbit navigation with touch drag, zoom limits, and a recenter control; avoid uncontrolled free camera motion on mobile.
3. Build real Gauntlets / native-menu destinations without deleting or hiding the game's existing menus.
4. Add a dedicated AstroPlus settings page.
5. Add editor QoL tools only after verifying the exact Geode/GD 2.2091 editor hooks and ensuring they are reversible.
6. Add additional star systems and a short hyperjump transition when destinations exceed the first system.

## Performance and safety
- Keep the starfield and transitions lightweight on Android.
- Use reduced-motion / effects settings if animations become excessive.
- Do not claim a destination works until it is implemented and tested.
