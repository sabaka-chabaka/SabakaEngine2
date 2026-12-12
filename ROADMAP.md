# D3D11 3D Engine Roadmap

Legend: **NEW** = added item, **CHG** = changed or moved item.

## Stage 1. Foundation
**MVP:** spinning cube, free-fly camera, wireframe toggle on F1.
```
[x] 01. Win32 window + main loop + delta time
[x] 02. D3D11 Device + SwapChain (flip model) + debug layer
[x] 03. Logger
[x] 04. Vertex / Index Buffer
[x] 05. HLSL shaders (VS + PS)
[x] 06. Camera + MVP matrices
[x] 07. Depth Buffer + Rasterizer State
[x] 08. Cube Mesh (factory method)
[x] 09. Input system (RawInput: keyboard + mouse)
[x] 10. Wireframe mode (F1)
[x] 11. Free-fly camera (WASD + mouse)                      NEW
[x] 12. Window resize handling                              NEW
```

## Stage 2. Textures and Color Space
**MVP:** textured objects and skybox, correct linear -> sRGB pipeline.
```
[x] 13. UV coordinates in vertices
[x] 14. Texture2D loading (stb_image) + mipmaps
[x] 15. Sampler State (point / bilinear / trilinear / anisotropic)
[x] 16. Basic textured shader
[ ] 17. Multi-texture (diffuse + specular map)
[ ] 18. Alpha blending, blend state
[ ] 19. Cubemap
[ ] 20. Skybox (separate shader, depth = 1.0)
[ ] 21. Render To Texture (HDR target R16G16B16A16_FLOAT)    CHG: moved earlier
[ ] 22. Fullscreen Quad                                     CHG: moved earlier
[ ] 23. Gamma Correction (sRGB formats, linear space)       CHG: moved earlier
[ ] 24. Tone Mapping (Reinhard / ACES)                      CHG: moved earlier
```

## Stage 3. Scene and Assets
**MVP:** scene with several OBJ models, hierarchy and materials.
```
[ ] 25. Transform component (pos + rot + scale -> Matrix)
[ ] 26. Entity (ID + components)
[ ] 27. Component base class (onUpdate, onRender)
[ ] 28. Scene (Entity registry, update + render loop)
[ ] 29. SceneHierarchy (parent-child transforms)
[ ] 30. Per-object Constant Buffer                          CHG: moved earlier
[ ] 31. Asset Handle (UUID + weak reference)                CHG: moved earlier
[ ] 32. Asset Manager (loading, cache, ref counting)        CHG: moved earlier
[ ] 33. Virtual File System (assets://)
[ ] 34. OBJ loader (tinyobjloader) via Asset Manager
[ ] 35. Material system (shader + parameters + textures)
[ ] 36. MeshRenderer component
[ ] 37. Bounding Box (AABB)
[ ] 38. Component property reflection (name, type, offset)  NEW
[ ] 39. Component serialization (JSON) built on reflection  NEW
[ ] 40. Basic profiling: Tracy + GPU timestamp queries      NEW
```

## Stage 4. Lighting
**MVP:** scene with multiple light sources, normal maps, PBR materials from glTF.
```
[ ] 41. Vertex normals + transformation in shader
[ ] 42. Ambient
[ ] 43. Directional Light
[ ] 44. Diffuse Lambert
[ ] 45. Specular Phong
[ ] 46. Specular Blinn-Phong
[ ] 47. Point Light (attenuation)
[ ] 48. Spot Light (inner/outer angle)
[ ] 49. Light Buffer (up to 16 lights in a CB)
[ ] 50. Normal Map (TBN, tangent space)
[ ] 51. glTF loader (tinygltf)                              CHG: moved here
[ ] 52. PBR metallic-roughness (Cook-Torrance)              NEW
[ ] 53. IBL (irradiance map, prefiltered specular, BRDF LUT)  NEW
```

## Stage 5. Shadows
**MVP:** stable soft shadows from a directional light on a large scene.
```
[ ] 54. Shadow Map
[ ] 55. Shadow Bias
[ ] 56. PCF filtering
[ ] 57. Cascaded Shadow Maps
```

## Stage 6. Dear ImGui Editor
**MVP:** build a scene with the mouse, save it, load it, press Play.
```
[ ] 58. ImGui integration (docking + viewports)             CHG: instead of Qt
[ ] 59. Viewport panel (render to texture -> ImGui::Image)
[ ] 60. Scene Hierarchy panel
[ ] 61. Inspector panel (built on reflection)
[ ] 62. Asset Browser
[ ] 63. Drag & drop assets into the scene
[ ] 64. Ray vs AABB + mouse picking                         CHG: no physics needed
[ ] 65. Gizmos (ImGuizmo): translate / rotate / scale
[ ] 66. Scene save/load (JSON)
[ ] 67. Undo / Redo (Command pattern)
[ ] 68. Play / Pause / Stop mode
[ ] 69. Shader Hot Reload (FileWatcher)
[ ] 70. Texture Hot Reload
```

## Stage 7. Physics and Audio
**MVP:** falling crates, collisions with sound, controllable character.
```
[ ] 71. Colliders (Box, Sphere, Capsule)
[ ] 72. Jolt Physics integration                            CHG: instead of PhysX
[ ] 73. RigidBody component
[ ] 74. Collision Callbacks (Enter/Stay/Exit)
[ ] 75. Physics Raycast
[ ] 76. CharacterController
[ ] 77. XAudio2 integration
[ ] 78. AudioClip (WAV/OGG)
[ ] 79. AudioSource component
[ ] 80. 3D Audio (position, attenuation)
[ ] 81. AudioMixer (channels, volume, pitch)
```

## Stage 8. Content and Asset Loading
**MVP:** animated character, particles, fast asynchronous loading.
```
[ ] 82. Binary mesh format (.smesh)
[ ] 83. Asset Import Pipeline (OBJ/glTF -> .smesh)
[ ] 84. Asynchronous loading (thread pool + std::future)
[ ] 85. Skeletal animation (skinning, clips, blending)      NEW
[ ] 86. Particle system (CPU first, then GPU)               NEW
[ ] 87. In-game UI and text (stb_truetype / ImGui backend)  NEW
```

## Stage 9. Optimization
**MVP:** a scene with thousands of objects holds a stable FPS, verified in Tracy.
```
[ ] 88. Frustum Culling (AABB vs 6 planes)
[ ] 89. Draw call sorting (by state / depth)                NEW
[ ] 90. Instancing (DrawIndexedInstanced)
[ ] 91. LOD system
[ ] 92. Depth Pre-pass
[ ] 93. Occlusion Culling (GPU query)
```

## Stage 10. Post-processing
**MVP:** "cinematic" look with a configurable effect stack.
```
[ ] 94. MSAA (separate MSAA texture + resolve)              CHG: not on the SwapChain
[ ] 95. FXAA
[ ] 96. Bloom
[ ] 97. Color Grading (3D LUT)
[ ] 98. Vignette + Chromatic Aberration
[ ] 99. SSAO
[ ] 100. Depth of Field
[ ] 101. Motion Blur (velocity buffer)
```

## Stage 11. C# Scripting
**MVP:** a C# script moves an object and reacts to input and collisions.
```
[ ] 102. Embed .NET CoreCLR (hostfxr)
[ ] 103. C API: export engine functions
[ ] 104. ScriptComponent
[ ] 105. Bindings: Transform, Input, Physics
[ ] 106. Script Hot Reload
[ ] 107. Debugger support (attach Rider)
```

## Stage 12. Release
```
[ ] 108. Publish Build (strip editor, pack assets, exe)
```

## Optional (after everything else)
```
[ ] Qt editor instead of ImGui (DX11 viewport in QWindow)
[ ] Deferred / Forward+ rendering
[ ] Rider/CLion plugin
```