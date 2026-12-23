# ============================================================
# Makefile -- Melody  (macOS + Linux, arm64 / x86_64)
# ============================================================

# ATTENTION : garder ce fichier en ASCII pur (pas d'accents), pour les
# systemes dont la locale n'est pas UTF-8 (Japon par exemple).
#
#   make                       compilation normale (LTO active)
#   make LTO=0                 sans optimisation a l'edition de liens
#   make CXX=g++-13            choisir le compilateur
#   make MARCH=-march=native   optimiser pour cette machine seulement
#
# Apres un changement d'options : make rebuild

OS   := $(shell uname -s)
ARCH := $(shell uname -m)
LTO  ?= 1

# ============================================================
# Flags d'Architecture (ARM 64 bits ou x86-64 avec AVX2)
# ============================================================

ifneq (,$(filter $(ARCH),arm64 aarch64))
    MARCH = -march=armv8-a+crc
else ifneq (,$(filter $(ARCH),x86_64 amd64))
    # x86-64-v3 = AVX2 + BMI1 + BMI2 + LZCNT + FMA
    MARCH = -march=x86-64-v3
else
    $(error Architecture $(ARCH) non supportee : x86-64 AVX2 ou ARM 64 bits requis)
endif

# ============================================================
# Compilateur et Flags specifiques par OS
# ============================================================

ifeq ($(OS), Darwin)
    CXX        = clang++
    SDK       := $(shell xcrun --sdk macosx --show-sdk-path)
    # version minimale de macOS (les Mac Intel s'arretent a macOS 26)
    MACOS_MIN ?= 11.0
    OS_FLAGS   = -arch $(ARCH) -isysroot $(SDK) -mmacosx-version-min=$(MACOS_MIN)
    LDLIBS     =
    VEC_FLAGS  = -fvectorize -fslp-vectorize
    WARN_FLAGS = -Wno-unused-private-field
    LDFLAGS_STRIP = -Wl,-dead_strip
else
    CXX       ?= g++
    OS_FLAGS   = -pthread
    LDLIBS     = -lm
    VEC_FLAGS  =
    WARN_FLAGS =
    LDFLAGS_STRIP = -s -Wl,--gc-sections
endif

# ============================================================
# LTO : permet d'integrer les fonctions d'un .cpp a l'autre
# (do_flips, count_flips...)
# ============================================================

IS_CLANG := $(shell LC_ALL=C $(CXX) --version 2>/dev/null | grep -ci clang)

LTO_FLAGS =
ifneq ($(LTO), 0)
    ifeq ($(IS_CLANG), 0)
        LTO_FLAGS = -flto=auto
    else ifeq ($(OS), Darwin)
        LTO_FLAGS = -flto=thin
    else ifneq (,$(shell command -v ld.lld 2>/dev/null))
        # clang sous Linux : LTO seulement si lld est installe
        LTO_FLAGS = -flto=thin -fuse-ld=lld
    endif
endif

# ============================================================
# Flags de compilation communs
# ============================================================

CXXFLAGS = -std=c++23             \
           $(MARCH)               \
           $(OS_FLAGS)            \
           -O3                    \
           $(LTO_FLAGS)           \
           -ffast-math            \
           -fomit-frame-pointer   \
           -ffunction-sections    \
           -fdata-sections        \
           $(VEC_FLAGS)           \
           -I./Roxane/RXRoxane    \
           -I./Roxane/GGS_Client  \
           -I./Roxane/Std_Client  \
           -Wall                  \
           -Wno-char-subscripts   \
           -Wno-reorder           \
           -Wno-misleading-indentation \
           $(WARN_FLAGS)

LDFLAGS = $(MARCH) $(OS_FLAGS) -O3 $(LTO_FLAGS) $(LDFLAGS_STRIP)

TARGET = build/Melody

# ============================================================
# Objets communs (toutes plateformes)
# ============================================================

OBJS = \
    build/GGSMessage.o         \
    build/GGSObjects.o         \
    build/ggsstream.o          \
    build/ODKStream.o          \
    build/OsMessage.o          \
    build/OsObjects.o          \
    build/sockbuf.o            \
    build/main.o               \
    build/RXBBPatterns.o       \
    build/RXBitBoard.o         \
    build/RXEndGame.o          \
    build/RXEngine.o           \
    build/RXEvaluation.o       \
    build/RXHashShallow.o      \
    build/RXHashTable.o        \
    build/RXMidGame.o          \
    build/RXMove.o             \
    build/RXRoxane.o           \
    build/RXSearch.o           \
    build/IOStdProtocol.o      \
    build/StdInput.o

# ============================================================
# Regles
# ============================================================

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)
	@echo "Build OK -> $(TARGET)  [$(OS)/$(ARCH)]"
	@du -h $(TARGET)

# ============================================================
# GGS Client
# ============================================================

build/%.o: Roxane/GGS_Client/%.cpp
	@mkdir -p build && $(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# ============================================================
# Main
# ============================================================

build/main.o: Roxane/main.cpp
	@mkdir -p build && $(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# ============================================================
# RXRoxane -- code generique
# ============================================================

build/%.o: Roxane/RXRoxane/%.cpp
	@mkdir -p build && $(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# ============================================================
# Std Client
# ============================================================

build/%.o: Roxane/Std_Client/%.cpp
	@mkdir -p build && $(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# ============================================================
# Utilitaires
# ============================================================

# Les poids (weight_*) sont aussi dans build/ : ne jamais effacer le dossier entier
clean:
	@rm -f build/*.o build/*.d $(TARGET)
	@echo "Objets et binaire supprimes (poids conserves)"

cleanobj:
	@rm -f build/*.o build/*.d
	@echo "Objets meutres"

rebuild:
	@$(MAKE) clean
	@$(MAKE) all

info:
	@echo "OS        : $(OS)"
	@echo "ARCH      : $(ARCH)"
	@echo "CXX       : $(CXX)"
	@echo "MARCH     : $(MARCH)"
	@echo "LTO       : $(LTO_FLAGS)"
	@echo "LDFLAGS   : $(LDFLAGS)"
	@echo "OBJS      : $(words $(OBJS)) fichiers"

-include $(wildcard build/*.d)

.PHONY: all clean cleanobj rebuild info
