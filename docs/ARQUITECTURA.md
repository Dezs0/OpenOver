# Arquitectura

## Capas

| Capa | Qué hace | Pieza que usamos | Por qué |
|---|---|---|---|
| CPU | Traduce x86-64 a ARM | Rosetta 2 (Apple) | Es la más rápida disponible y viene con macOS |
| Sistema | Implementa la API de Windows | Wine (builds de Gcenx, base de CodeWeavers) | Décadas de trabajo; reescribirlo no tiene sentido |
| Gráficos | DirectX 11 → Metal | DXMT (abierto) / D3DMetal (Apple GPTK) | Traducción directa a Metal, sin pasar por Vulkan |
| Gráficos (alternativa) | DirectX 11 → Vulkan → Metal | DXVK + MoltenVK | Más compatible, pero con una capa extra |
| OpenOver | Instala, configura y lanza | `bin/openover` (hoy), app SwiftUI (después) | Aquí está nuestro valor añadido |

## Dónde podemos ganarle a CrossOver

CrossOver tiene que servir para miles de programas. Nosotros solo para uno, así que podemos:

1. **Prefijo mínimo y dedicado** a Steam + CS2, sin nada más instalado.
2. **Sincronización rápida** (MSync/ESync) activada por defecto.
3. **Logs de Wine apagados** (`WINEDEBUG=-all`), que en juegos cuestan FPS.
4. **Elegir la mejor traducción gráfica** para CS2 y medirla, en vez de usar la general.
5. **Resolución y escalado Retina** ajustados: renderizar a resolución nativa en un MacBook Air es lo que más FPS cuesta.
6. **Benchmarks reproducibles** (misma demo, mismo mapa) para comparar cada cambio contra CrossOver.

Lo que **no** podemos cambiar: el coste de Rosetta y el de traducir a Metal. Y en un MacBook Air, sin ventilador, el chip baja de frecuencia en partidas largas.

## Estructura del repositorio

```
bin/openover          Herramienta de terminal (hito 1)
docs/                 Arquitectura y hoja de ruta
```

## Dónde se guardan las cosas en el Mac

| Ruta | Contenido |
|---|---|
| `~/Library/Application Support/OpenOver/wine` | Build de Wine |
| `~/Library/Application Support/OpenOver/prefixes/cs2` | Prefijo de Windows con Steam y CS2 |
| `~/Library/Caches/OpenOver` | Descargas |
| `~/Library/Logs/OpenOver` | Logs |
