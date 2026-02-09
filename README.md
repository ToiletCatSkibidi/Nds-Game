# 🎮 WWII Combat DS - Shooter Multijugador para Nintendo DS

## 📋 DESCRIPCIÓN

Shooter FPS de la Segunda Guerra Mundial para Nintendo DS con:
- ✅ Multijugador online (hasta 8 jugadores)
- ✅ Sistema de bots con IA
- ✅ 5 armas históricas (M1 Garand, Thompson, Kar98k, MP40, BAR)
- ✅ Sangre y Gore realista
- ✅ Sistema de puntuación en tiempo real
- ✅ Salas personalizables
- ✅ Controles táctiles optimizados para DS

---

## 🚀 CÓMO COMPILAR SIN INSTALAR NADA

### OPCIÓN 1: Usar un Servicio Online (RECOMENDADO)

#### A) Compilador Online de C (Para probar el código)
1. Ve a: https://www.onlinegdb.com/online_c_compiler
2. Pega el contenido de `main.c`
3. Click en "Run"
4. **NOTA**: Esto solo compila para PC, NO genera .nds

#### B) GitHub Codespaces (Genera .nds REAL)
1. Ve a: https://github.com
2. Crea una cuenta gratuita
3. Crea un nuevo repositorio
4. Click en "Code" → "Codespaces" → "Create codespace"
5. En la terminal, ejecuta:
```bash
# Instalar devkitPro
wget https://github.com/devkitPro/pacman/releases/download/v1.0.2/devkitpro-pacman.amd64.deb
sudo apt install ./devkitpro-pacman.amd64.deb
sudo dkp-pacman -S nds-dev

# Configurar variables
export DEVKITPRO=/opt/devkitpro
export DEVKITARM=${DEVKITPRO}/devkitARM

# Copiar archivos
mkdir source
cp main.c source/
cp Makefile .

# Compilar
make

# Descargar el archivo .nds
# Aparecerá en el explorador de archivos
```

#### C) Replit (Más fácil)
1. Ve a: https://replit.com
2. Crea cuenta gratuita
3. New Repl → Import from GitHub
4. Sube los archivos main.c y Makefile
5. En Shell ejecuta:
```bash
bash setup.sh
make
```

---

### OPCIÓN 2: Google Colab (100% Gratis, Sin Instalar)

1. Ve a: https://colab.research.google.com
2. Crea un nuevo notebook
3. Pega este código en una celda:

```python
# Instalar devkitPro
!wget https://github.com/devkitPro/pacman/releases/download/v1.0.2/devkitpro-pacman.amd64.deb
!apt install -y ./devkitpro-pacman.amd64.deb
!dkp-pacman -Sy --noconfirm nds-dev

# Configurar
import os
os.environ['DEVKITPRO'] = '/opt/devkitpro'
os.environ['DEVKITARM'] = '/opt/devkitpro/devkitARM'

# Crear proyecto
!mkdir -p wwii_combat_ds/source
!mkdir -p wwii_combat_ds/build

# Copiar main.c (pegar contenido aquí)
with open('wwii_combat_ds/source/main.c', 'w') as f:
    f.write('''
    [PEGAR AQUÍ EL CONTENIDO DE main.c]
    ''')

# Copiar Makefile
with open('wwii_combat_ds/Makefile', 'w') as f:
    f.write('''
    [PEGAR AQUÍ EL CONTENIDO DE Makefile]
    ''')

# Compilar
!cd wwii_combat_ds && make

# Descargar
from google.colab import files
files.download('wwii_combat_ds/wwii_combat_ds.nds')
```

4. Ejecuta la celda
5. Descarga el archivo .nds

---

### OPCIÓN 3: Gitpod (Browser IDE)

1. Ve a: https://gitpod.io
2. Registrate con GitHub
3. Nuevo workspace
4. Ejecuta en terminal:

```bash
# Instalar devkitPro
curl -L https://github.com/devkitPro/pacman/releases/download/v1.0.2/devkitpro-pacman.amd64.deb -o devkitpro.deb
sudo apt install -y ./devkitpro.deb
sudo dkp-pacman -Sy --noconfirm nds-dev

# Setup
export DEVKITPRO=/opt/devkitpro
export DEVKITARM=${DEVKITPRO}/devkitARM

# Compilar
mkdir source
mv main.c source/
make
```

---

## 📦 ESTRUCTURA DEL PROYECTO

```
wwii_combat_ds/
├── source/
│   └── main.c          # Código principal del juego
├── Makefile            # Instrucciones de compilación
├── README.md           # Este archivo
└── wwii_combat_ds.nds  # ROM generada (después de compilar)
```

---

## 🎮 CARACTERÍSTICAS DEL JUEGO

### Armas Disponibles
1. **M1 Garand** - Fusil semiautomático (8 balas, daño 40)
2. **Thompson M1928** - Subfusil (30 balas, daño 25)
3. **Kar98k** - Rifle de cerrojo (5 balas, daño 80)
4. **MP40** - Subfusil alemán (32 balas, daño 22)
5. **BAR M1918** - Ametralladora ligera (20 balas, daño 45)

### Controles

**Nintendo DS:**
- **D-Pad**: Movimiento
- **A**: Disparar
- **B**: Recargar
- **L/R**: Cambiar arma
- **Touch Screen**: Apuntar (tocar para dirigir la mira)
- **Start**: Menú de pausa

**Pantalla Superior:** Vista del juego (combate)
**Pantalla Inferior:** HUD, munición, tabla de puntuaciones

### Modos de Juego
- **Deathmatch**: Elimina enemigos para ganar puntos
- **Multijugador Local**: Hasta 8 jugadores via WiFi
- **Bots**: Agrega hasta 16 bots con IA

---

## 🩸 SISTEMA DE GORE

El juego incluye efectos realistas de sangre:
- Partículas de sangre al impactar enemigos
- Mayor cantidad de gore al eliminar enemigos
- Física de partículas con gravedad
- Colores rojos intensos para mayor realismo

---

## 🌐 MULTIJUGADOR ONLINE

### Crear Sala:
1. Menú principal → "Crear Sala"
2. Configura nombre, mapa y número de bots
3. Comparte el código de sala con amigos

### Unirse:
1. Menú principal → "Unirse a Sala"
2. Ingresa el código de sala
3. Espera a que el host inicie

**Requisitos:**
- Nintendo DS con WiFi
- Mismo archivo .nds en todos los DS
- Conexión WiFi local

---

## 📝 NOTAS IMPORTANTES

### ⚠️ Limitaciones:
- El multijugador online requiere configuración de servidor adicional
- Los gráficos son 2D sprite-based debido a las limitaciones del DS
- El gore es visual únicamente (partículas rojas)

### ✅ Funciona en:
- Nintendo DS Original
- Nintendo DS Lite
- Nintendo DSi (modo DS)
- Nintendo 3DS (modo DS)
- Emuladores: DeSmuME, melonDS, NO$GBA

---

## 🔧 SOLUCIÓN DE PROBLEMAS

### "Error: DEVKITARM not set"
Ejecuta:
```bash
export DEVKITPRO=/opt/devkitpro
export DEVKITARM=${DEVKITPRO}/devkitARM
```

### "libnds not found"
Instala:
```bash
sudo dkp-pacman -S nds-dev
```

### "Permission denied"
```bash
sudo chmod +x Makefile
```

### El .nds no funciona en mi DS
- Necesitas una flashcard (R4, Acekard, etc.)
- O usa un emulador en PC

---

## 🎯 ROADMAP

- [ ] Más mapas (Stalingrado, Berlín, Ardenas)
- [ ] Sistema de clases (Asalto, Francotirador, Médico)
- [ ] Vehículos (Tanques, Jeeps)
- [ ] Modo campaña
- [ ] Mejoras gráficas
- [ ] Sonido y música

---

## 📄 LICENCIA

Proyecto educativo - Uso libre

**AVISO:** Nintendo DS y todos los logos son marcas registradas de Nintendo.
Este es un proyecto fan-made no oficial.

---

## 👨‍💻 COMPILACIÓN LOCAL (Si quieres instalar devkitPro)

Para quienes quieran compilar localmente:

### Windows:
1. Descarga devkitPro installer: https://github.com/devkitPro/installer/releases
2. Instala "Nintendo DS Development"
3. Abre msys2
4. Navega al directorio del proyecto
5. `make`

### Linux/Mac:
```bash
wget https://github.com/devkitPro/pacman/releases/latest/download/devkitpro-pacman.deb
sudo dpkg -i devkitpro-pacman.deb
sudo dkp-pacman -S nds-dev
export DEVKITPRO=/opt/devkitpro
export DEVKITARM=${DEVKITPRO}/devkitARM
make
```

---

## 🎮 ¡DISFRUTA EL JUEGO!

Una vez compilado, carga el archivo `wwii_combat_ds.nds` en tu flashcard o emulador.

**Emuladores recomendados:**
- DeSmuME (Windows/Mac/Linux)
- melonDS (Windows/Linux)
- DraStic (Android)

---

## 📞 SOPORTE

Si tienes problemas compilando:
1. Verifica que devkitPro esté instalado correctamente
2. Asegúrate de tener libnds
3. Revisa que las variables DEVKITPRO y DEVKITARM estén configuradas
4. Prueba en un servicio online primero

---

**¡Buena suerte en el campo de batalla, soldado!** 🎖️
