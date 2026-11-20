# ==============================================================================
# Prophet Genesis - Makefile
# ==============================================================================
# Comandi principali (eseguire dalla root del progetto):
#   mingw32-make          -> compila in modalità Debug (simboli di debug, -O0)
#   mingw32-make release  -> compila in modalità Release (ottimizzato -O2)
#   mingw32-make run      -> compila (se necessario) ed esegue il gioco
#   mingw32-make clean    -> rimuove file oggetto e binari compilati
# (Su Linux/macOS/MSYS2 usare 'make' al posto di 'mingw32-make')
# ==============================================================================

CXX       := g++

SRC_DIR   := Script/src
INC_DIR   := Script/include
BUILD_DIR := Script/build
BIN_DIR   := Script/bin

# Rilevamento OS (Windows nativo / PowerShell / CMD vs Unix / MSYS2)
ifeq ($(OS),Windows_NT)
	EXEEXT      := .exe
	MKDIR_P      = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
	CLEAR_CMD    = cls
	RUN_CMD      = $(subst /,\,$(TARGET))
	START_BANNER = powershell -NoProfile -Command "[Console]::OutputEncoding=[Text.Encoding]::UTF8; Write-Host ('{0}[1;38;5;208m{1} INIZIO ESECUZIONE{0}[0m' -f [char]27, [char]0x25B8)"
	END_BANNER   = powershell -NoProfile -Command "[Console]::OutputEncoding=[Text.Encoding]::UTF8; Write-Host ('{0}[1;31m{1} ESECUZIONE TERMINATA{0}[0m' -f [char]27, [char]0x25B8)"
else
	EXEEXT      :=
	MKDIR_P      = mkdir -p "$(1)"
	CLEAR_CMD    = clear
	RUN_CMD      = ./$(TARGET)
	START_BANNER = printf "\033[1;38;5;208m▸ INIZIO ESECUZIONE\033[0m\n"
	END_BANNER   = printf "\033[1;31m▸ ESECUZIONE TERMINATA\033[0m\n"
endif

TARGET := $(BIN_DIR)/prophet_genesis$(EXEEXT)

# Standard C++ e warning rigorosi (ottimi per imparare a scrivere C++ pulito)
STD_FLAGS  := -std=c++20
WARN_FLAGS := -Wall -Wextra -Wpedantic -Wshadow -Wconversion
INC_FLAGS  := -I$(INC_DIR)
DEP_FLAGS  := -MMD -MP

# Flag di default: modalità Debug
CXXFLAGS := $(STD_FLAGS) $(WARN_FLAGS) $(INC_FLAGS) $(DEP_FLAGS) -g -O0
LDFLAGS  :=
LDLIBS   :=

# Ricerca ricorsiva portabile di tutti i file .cpp in SRC_DIR (senza 'find')
rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))
SRCS := $(call rwildcard,$(SRC_DIR),*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all debug release run clean

all: debug

debug: $(TARGET)

release:
	$(MAKE) clean
	$(MAKE) CXXFLAGS="$(STD_FLAGS) $(WARN_FLAGS) $(INC_FLAGS) $(DEP_FLAGS) -O2 -DNDEBUG" $(TARGET)

# Linking finale dell'eseguibile in Script/bin/
$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(LDFLAGS) $(OBJS) -o $@ $(LDLIBS)

# Compilazione di ogni .cpp nel corrispondente .o dentro Script/build/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@$(call MKDIR_P,$(patsubst %/,%,$(dir $@)))
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BIN_DIR):
	@$(call MKDIR_P,$(BIN_DIR))

run: $(TARGET)
	@$(CLEAR_CMD)
	@$(START_BANNER)
	@$(RUN_CMD)
	@$(END_BANNER)

clean:
ifeq ($(OS),Windows_NT)
	@if exist "$(subst /,\,$(BUILD_DIR))" rmdir /S /Q "$(subst /,\,$(BUILD_DIR))"
	@if exist "$(subst /,\,$(TARGET))" del /F /Q "$(subst /,\,$(TARGET))"
else
	rm -rf $(BUILD_DIR) $(TARGET)
endif

# Include automaticamente le dipendenze degli header (.d)
-include $(DEPS)
