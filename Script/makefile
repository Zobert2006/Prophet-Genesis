# ==============================================================================
# Prophet Genesis - Makefile
# ==============================================================================
# Comandi principali (eseguire dalla cartella Script/):
#   make          -> compila in modalità Debug (simboli di debug, nessuna ottimizzazione)
#   make release  -> compila in modalità Release (ottimizzato -O2)
#   make run      -> compila (se necessario) ed esegue il gioco
#   make clean    -> rimuove file oggetto e binari compilati
# ==============================================================================

CXX      := g++
TARGET   := bin/prophet_genesis

SRC_DIR  := src
INC_DIR  := include
BUILD_DIR := build
BIN_DIR  := bin

# Standard C++ e warning rigorosi (ottimi per imparare a scrivere C++ pulito)
STD_FLAGS  := -std=c++20
WARN_FLAGS := -Wall -Wextra -Wpedantic -Wshadow -Wconversion
INC_FLAGS  := -I$(INC_DIR)
DEP_FLAGS  := -MMD -MP

# Flag di default: modalità Debug
CXXFLAGS := $(STD_FLAGS) $(WARN_FLAGS) $(INC_FLAGS) $(DEP_FLAGS) -g -O0
LDFLAGS  :=
LDLIBS   :=

# Trova ricorsivamente tutti i file .cpp in src/
SRCS := $(shell find $(SRC_DIR) -type f -name '*.cpp')
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all debug release run clean

all: debug

debug: $(TARGET)

release: CXXFLAGS := $(STD_FLAGS) $(WARN_FLAGS) $(INC_FLAGS) $(DEP_FLAGS) -O2 -DNDEBUG
release: clean $(TARGET)

# Linking finale dell'eseguibile in bin/
$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(LDFLAGS) $(OBJS) -o $@ $(LDLIBS)

# Compilazione di ogni .cpp nel corrispondente .o dentro build/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Include automaticamente le dipendenze degli header (.d)
-include $(DEPS)
