# Hoja de ruta

## Hito 1: que arranque CS2 (en curso)
- [x] `openover doctor`: revisa chip, RAM, Rosetta, espacio
- [x] Instalar Wine automáticamente
- [x] Crear prefijo dedicado e instalar Steam
- [x] Lanzar CS2 con opciones ajustadas
- [x] Probado en un MacBook Air M5 (macOS 27.2.1): Wine 11.21 Staging + prefijo + Steam en 53 s, 1,2 GB en disco
- [x] Gráficos por Vulkan (`-vulkan` → MoltenVK → Metal) por defecto, en vez de wined3d (OpenGL)
- [ ] Iniciar sesión en Steam, instalar CS2 y medir FPS

## Hito 2: gráficos rápidos
- [ ] Integrar DXMT (DirectX 11 → Metal, código abierto). Requiere una Wine que exponga los símbolos de `winemac.drv` (la Wine de código abierto de CrossOver 24+ sirve; la wine-staging de Gcenx probablemente no)
- [ ] Escalado MetalFX con DXMT (`DXMT_METALFX_SPATIAL_SWAPCHAIN=1`): renderizar a menos resolución y escalar, clave en un MacBook Air
- [ ] Soporte opcional para D3DMetal si el usuario instala GPTK de Apple
- [ ] Alternativa DXVK + MoltenVK
- [ ] Elegir automáticamente la más rápida

## Hito 3: medir y ganar
- [ ] Benchmark reproducible (demo fija) con FPS medio y 1% bajos
- [ ] Comparativa contra CrossOver en el mismo Mac
- [ ] Perfiles de calidad para MacBook Air (sin ventilador) y MacBook Pro

## Hito 4: app
- [ ] App SwiftUI con un botón "Jugar CS2"
- [ ] Actualizaciones de Wine/DXMT desde la app
- [ ] Firmado y notarizado para distribuirla
