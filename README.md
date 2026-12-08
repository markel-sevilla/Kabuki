# Kabuki
Kabuki is an OpenGL 4.3 based lightweight library written in C++20/23. The main idea is to abstract OpenGL while giving enough modularity to create new features using the rendering system.

## Features

- Modern OpenGL
- Shader management
- Vertex and Index Buffers
- Vertex Array Objects
- Texture loading
- Camera abstraction
- Deferred rendering API
- Lighting and shadows
- Decals
- PBR
- Ambient Occlussion
- Debug Rendering
- Picking with Kd Trees and GJK
- BVHs
- Header-only utilities where appropriate

## Dependencies

- OpenGL
- Vulkan
- GLFW
- GLAD
- GLM
- stb
- gltf 
- 

## Building

- Demo building: make / make build.
- Demo execution: ./build/Kabuki

- Test building and execution: make test.

## Example
// TODO

## Project Structure
//TODO

## Deferred Rendering Status

The deferred renderer has reached the following migration state:

- [X] G-buffer for position, normal, diffuse/specular, and depth
- [X] Named G-buffer attachments
- [X] Ambient pass
- [X] Point-light pass
- [X] Directional-light pass
- [X] Three directional shadow depth buffers
- [ ] Point lights integrated with G-buffer depth testing
- [ ] Stabilize directional-light pass without shadows
- [ ] Replace view-dependent directional-light evaluation with a stable camera-independent setup
- [ ] Directional shadow sampling and PCF, or use a scene-scaled single shadow map instead of cascades for closed scenes
- [ ] Decals
- [ ] Ambient occlusion and bilateral filtering
- [ ] Bloom
- [ ] G-buffer debug views
- [ ] Dynamic framebuffer resize

The current rendering pass order is: shadow maps, geometry pass, ambient pass, directional-light pass, point-light pass, and display pass.

Pencil rendering, hatching, contour, distortion, and edge techniques are intentionally outside the current deferred-renderer migration and are planned for a later independent subsystem phase.

## Roadmap

- [X] Window creation
- [X] Debug logger
- [X] Model loading
- [X] KShader abstraction
- [X] KMesh class
- [X] KTexture Class
- [X] KVertex Class
- [X] KMaterial Class
    - [ ] PBR materials
- [X] KPipeline system:
    -   [X] Specific KRender class to differentitate between rendering modes:
        -   [X]  Deferred renderer
        -   []  Fwd renderer
        -   []  Inst renderer
        -   []  RayT renderer
    -   [X] KPass system
    -   [X] KBuffer attachment
    -   [X] KAttachment system
- [ ] Gltf Mesh/Scene loading:
    -   [X] Basic loading
    -   [ ] Add multithreading 
- [ ] General lighting effects:
    - [X] Point Light 
    - [X] Dir Light
    - [X] Ambient Light
    - [ ] Ambient Occ
- [ ] Texture Mapping effects:
    - [ ] Decals
    - [ ] CubeMaps
    - [ ] Normal mapping
- [ ] Picking with KD-Trees and GJK
- [ ] Compute shaders
- [ ] Post-release documentation
- [ ] Unit tests:
    - [X]  Testing framework make pipeline
    - [ ]  Basic testing for classes (Continuous task)
- [ ] Clean up warnings
## Contributing

Contributions are welcome!

Feel free to open an issue or submit a pull request.

## Next issue

Testing framework

## License

MIT License
