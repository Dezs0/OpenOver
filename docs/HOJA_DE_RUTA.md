# Hoja de ruta

## Hito 1: que arranque CS2 (casi listo)
- [x] `openover doctor`: revisa chip, RAM, Rosetta, espacio
- [x] Instalar Wine automáticamente
- [x] Crear prefijo dedicado e instalar Steam
- [x] Lanzar CS2 con opciones ajustadas
- [x] Probado en un MacBook Air M5 (macOS 27.2.1): Wine 11.21 Staging + prefijo + Steam en 53 s, 1,2 GB en disco
- [x] Gráficos por Vulkan (`-vulkan` → MoltenVK → Metal) por defecto, en vez de wined3d (OpenGL)
- [x] Diagnóstico: con wine-staging y wine-devel 11.21 la ventana de Steam sale negra (el navegador interno no se dibuja en macOS). Probado con -cef-disable-gpu, -no-cef-sandbox, -cef-in-process-gpu, -cef-single-process, dwrite desactivado, Windows 7 y escritorio virtual. GPTK 3.0-3 de Gcenx es Wine 7.7 y se cae con el Steam actual
- [x] Wrapper de `steamwebhelper.exe` que añade `--disable-gpu --single-process` (steam.exe no reenvía esas opciones): `wrapper/` + `openover patch-steam`
- [x] Compilar la Wine de código abierto de CrossOver 26.3.0 (Wine 11.0) en GitHub Actions y usarla por defecto (`~/Library/Application Support/OpenOver/wine-cx`)
- [x] **Ventana de Steam arreglada** (MacBook Air M5, 28-11-2026): Wine de CrossOver + wrapper → la pantalla de inicio de sesión se dibuja. Solo Wine de CrossOver sin wrapper: sigue negra. Staging sin wrapper: negra (staging con wrapper, sin probar)
- [ ] Iniciar sesión en Steam, instalar CS2 y medir FPS

## Hito 2: gráficos rápidos
- [x] Republicar la build oficial de DXMT como release (`.github/workflows/fetch-dxmt.yml`)
- [x] `openover install-dxmt` / `uninstall-dxmt` y `OPENOVER_RENDERER=dxmt`
- [ ] Probar DXMT con CS2 en el Mac. Integrar DXMT (DirectX 11 → Metal, código abierto). Requiere una Wine que exponga los símbolos de `winemac.drv` (la Wine de código abierto de CrossOver 24+ sirve; la wine-staging de Gcenx probablemente no)
- [x] Opción `OPENOVER_METALFX=1` (activa `DXMT_METALFX_SPATIAL_SWAPCHAIN`). Falta medirla: renderiza a menos resolución y escala, clave en un MacBook Air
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
