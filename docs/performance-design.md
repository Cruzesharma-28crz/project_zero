# Performance design

Target baseline: Intel Core i3-M 370-class CPU, 8 GB RAM and integrated graphics. The initial target is a responsive editor and approximately 30 FPS in a small scene; this is a target to validate, not a measured guarantee.

- Start with simple geometry and conservative viewport dimensions.
- Keep MSAA optional and allow it to be disabled.
- Avoid expensive real-time shadows by default.
- Use frustum culling, distance LOD and chunk streaming for large worlds.
- Preserve adaptive quality and staggered simulation policies.
- Cache dependencies and use parallel build limits on low-memory machines.
- Profile CPU and GPU frame times before adding effects.
- Provide low, balanced and high quality profiles in later editor settings.
