# OpenOver

Alternativa de código abierto a CrossOver, enfocada en un solo objetivo: **jugar Counter-Strike 2 en macOS con Apple Silicon con el mejor rendimiento posible.**

OpenOver no reescribe Wine. Lo empaqueta y lo configura solo para CS2, con ajustes probados que una herramienta general como CrossOver no puede aplicar por defecto.

> Estado: **hito 1 casi listo** (herramienta de terminal). Steam ya funciona en un MacBook Air M5; falta probar CS2. Todavía no es para usuarios finales.

## Cómo funciona

```
CS2 (x86-64, DirectX 11)
   │
   ├── Rosetta 2 ............ traduce instrucciones x86-64 → ARM
   ├── Wine ................. traduce llamadas de Windows → macOS
   └── DXMT / D3DMetal ...... traduce DirectX 11 → Metal
                                   │
                              GPU de Apple
```

Más detalle en [docs/ARQUITECTURA.md](docs/ARQUITECTURA.md) y la hoja de ruta en [docs/HOJA_DE_RUTA.md](docs/HOJA_DE_RUTA.md).

## Uso (hito 1)

```sh
git clone https://github.com/Dezs0/openover.git
cd openover
./bin/openover doctor     # revisa tu Mac
./bin/openover setup      # instala la Wine de CrossOver, crea el prefijo e instala Steam
./bin/openover steam      # inicia sesión e instala CS2
./bin/openover cs2        # juega (gráficos por Vulkan → MoltenVK)

# Opcional, más rápido según pruebas públicas: DirectX 11 → Metal con DXMT
./bin/openover install-dxmt
OPENOVER_RENDERER=dxmt ./bin/openover cs2
OPENOVER_RENDERER=dxmt OPENOVER_METALFX=1 ./bin/openover cs2   # + escalado MetalFX
```

### Qué hace distinto a una Wine normal

- Usa una **Wine compilada desde el código abierto de CrossOver** (en GitHub Actions, ver releases), no la Wine normal.
- **Arregla la ventana negra de Steam**: `steam.exe` no pasa opciones al navegador interno de Steam, así que OpenOver pone un pequeño programa ([`wrapper/`](wrapper/)) delante de `steamwebhelper.exe` que lo arranca con `--disable-gpu --single-process`.

Todo se guarda en `~/Library/Application Support/OpenOver`. Para desinstalar, borra esa carpeta.

## Requisitos

- Mac con Apple Silicon (M1 o superior)
- macOS 14 o superior
- Rosetta 2 (`softwareupdate --install-rosetta --agree-to-license`)
- 16 GB de RAM recomendados y unos 45 GB libres

## Anti-cheat (léelo)

CS2 usa VAC. VAC normalmente funciona bajo Wine porque OpenOver no modifica ni inyecta nada en el proceso del juego. Aun así **no hay garantía de que Valve no banee cuentas por jugar con una capa de compatibilidad.** Úsalo bajo tu propio riesgo; recomendamos probar primero con una cuenta secundaria.

## Licencia

LGPL-2.1, la misma que Wine. Ver [LICENSE](LICENSE).
