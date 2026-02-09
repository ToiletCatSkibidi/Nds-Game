#!/bin/bash

# ============================================
# SCRIPT DE COMPILACIÓN AUTOMÁTICA
# Para compilar WWII Combat DS sin instalar nada localmente
# ============================================

echo "============================================"
echo "  WWII Combat DS - Auto Setup"
echo "============================================"
echo ""

# Detectar sistema operativo
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    OS="linux"
    INSTALLER="devkitpro-pacman.amd64.deb"
elif [[ "$OSTYPE" == "darwin"* ]]; then
    OS="mac"
    INSTALLER="devkitpro-pacman-installer.pkg"
else
    echo "⚠️  Sistema no soportado automáticamente"
    echo "Por favor usa una de las opciones online del README"
    exit 1
fi

echo "✓ Sistema detectado: $OS"
echo ""

# Paso 1: Descargar devkitPro
echo "📥 Descargando devkitPro..."
if [ "$OS" == "linux" ]; then
    wget -q https://github.com/devkitPro/pacman/releases/download/v1.0.2/devkitpro-pacman.amd64.deb -O devkitpro.deb
    
    echo "📦 Instalando devkitPro..."
    sudo apt install -y ./devkitpro.deb 2>/dev/null
    
    if [ $? -ne 0 ]; then
        echo "⚠️  Necesitas permisos de administrador"
        echo "Ejecuta: sudo bash setup.sh"
        exit 1
    fi
fi

# Paso 2: Instalar herramientas NDS
echo "🔧 Instalando herramientas NDS..."
sudo dkp-pacman -Sy --noconfirm nds-dev 2>/dev/null

# Paso 3: Configurar variables de entorno
echo "⚙️  Configurando variables..."
export DEVKITPRO=/opt/devkitpro
export DEVKITARM=${DEVKITPRO}/devkitARM
export PATH=${DEVKITARM}/bin:$PATH

# Guardar en bashrc para uso futuro
echo "export DEVKITPRO=/opt/devkitpro" >> ~/.bashrc
echo "export DEVKITARM=\${DEVKITPRO}/devkitARM" >> ~/.bashrc
echo "export PATH=\${DEVKITARM}/bin:\$PATH" >> ~/.bashrc

# Paso 4: Crear estructura de proyecto
echo "📁 Creando estructura del proyecto..."
mkdir -p source
mkdir -p build
mkdir -p data
mkdir -p include

# Mover archivos si existen
if [ -f "main.c" ]; then
    mv main.c source/
    echo "✓ main.c movido a source/"
fi

# Paso 5: Compilar
echo ""
echo "🔨 Compilando WWII Combat DS..."
echo "============================================"
make clean 2>/dev/null
make

# Verificar resultado
if [ -f "wwii_combat_ds.nds" ]; then
    echo ""
    echo "============================================"
    echo "✅ ¡COMPILACIÓN EXITOSA!"
    echo "============================================"
    echo ""
    echo "📦 Archivo generado: wwii_combat_ds.nds"
    echo ""
    echo "🎮 Cómo jugarlo:"
    echo "  1. Flashcard (R4, Acekard): Copia el .nds a la SD"
    echo "  2. Emulador: Abre con DeSmuME o melonDS"
    echo ""
    echo "============================================"
    ls -lh wwii_combat_ds.nds
    echo "============================================"
else
    echo ""
    echo "============================================"
    echo "❌ ERROR EN LA COMPILACIÓN"
    echo "============================================"
    echo ""
    echo "Posibles soluciones:"
    echo "  1. Verifica que main.c esté en source/"
    echo "  2. Revisa el Makefile"
    echo "  3. Ejecuta: make clean && make"
    echo "  4. Prueba una opción online del README"
    echo ""
fi
