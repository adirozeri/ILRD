#==============================================================================
# VARIABLES AND CONFIGURATION
#==============================================================================

# Define known make targets to exclude from being treated as module names
MAKE_TARGETS = all clean debug release run vlg run_release vlg_release \
               debug_so release_so test run_shared vlg_shared \
               vlg_shared_math run_shared_math

# Get command line arguments
FIRST_ARG = $(firstword $(MAKECMDGOALS))
SECOND_ARG = $(word 2,$(MAKECMDGOALS))

# Determine module name: use second arg if first is a make target
ifeq ($(filter $(FIRST_ARG),$(MAKE_TARGETS)),$(FIRST_ARG))
ifneq ($(SECOND_ARG),)
ifeq ($(filter $(SECOND_ARG),$(MAKE_TARGETS)),)
NAME = $(SECOND_ARG)
endif
endif
else
ifneq ($(FIRST_ARG),)
NAME = $(FIRST_ARG)
endif
endif

# Default to ds/VSA if no module name provided
NAME ?= ds/VSA

# Parse module name for directory prefix
ifneq ($(findstring /,$(NAME)),)
MODULE_DIR = $(dir $(NAME))
TARGET = $(notdir $(NAME))
else
MODULE_DIR = ds/
TARGET = $(NAME)
endif

# Get all arguments after module name (3rd word onwards for runtime args)
RUNTIME_ARGS = $(wordlist 3,$(words $(MAKECMDGOALS)),$(MAKECMDGOALS))

# Override ARGS with command-line runtime arguments if provided
ifneq ($(RUNTIME_ARGS),)
ARGS = $(RUNTIME_ARGS)
endif

ARGS ?=
INCLUDE_DIR = ./$(MODULE_DIR)include
DS_INCLUDE_DIR = ./ds/include
SYS_PROG_INCLUDE_DIR = ./system_programming/include
PROJECTS_INCLUDE_DIR = ./projects/include
SRC_DIR = ./$(MODULE_DIR)src
TEST_DIR = ./$(MODULE_DIR)test
DEBUG_DIR = ./$(MODULE_DIR)bin/debug
RELEASE_DIR = ./$(MODULE_DIR)bin/release

CC = gcc
CPPFLAGS = -I$(INCLUDE_DIR) -I$(DS_INCLUDE_DIR) -I$(SYS_PROG_INCLUDE_DIR) -I$(PROJECTS_INCLUDE_DIR)
CFLAGS = -ansi -pedantic-errors -Wall -Wextra
ifdef DEBUG
CFLAGS_DEBUG = -g -DDEBUG
else
CFLAGS_DEBUG = -g
endif
CFLAGS_RELEASE = -O3 -DNDEBUG
GD = $(CC) $(CFLAGS) $(CFLAGS_DEBUG)
GR = $(CC) $(CFLAGS) $(CFLAGS_RELEASE)

# Tools
VLG = valgrind
VLGFLAGS = --leak-check=yes --track-origins=yes
FPIC = -fPIC

#==============================================================================
# MODULE DEPENDENCIES CONFIGURATION
#==============================================================================

SCHEDULER_DEPS = PriorityQueue Task ILRD_Uuid SortedList DLL
QUEUE_DEPS = SLL
FSQ_DEPS = SLL 
SORTEDLIST_DEPS = DLL
PRIORITYQUEUE_DEPS = SortedList DLL
RECURSION_DEPS = Stack
HASHTABLE_DEPS = DLL
HEAP_DEPS = Vector
HEAPPQ_DEPS = Heap Vector
SCHEDPQ_DEPS = Heap_PQ Task ILRD_Uuid Heap Vector
DHCP_DEPS = Trie
KNIGHT_DEPS = BitArray
PRODUCERSCONSUMERS_DEPS = CircularBufferThreadSafe SLL CircularBuffer FixedSizeQueue
REALTIMEALARM_DEPS = Scheduler PriorityQueue Task ILRD_Uuid SortedList DLL
WATCHDOG_DEPS = Scheduler PriorityQueue Task ILRD_Uuid SortedList DLL


#==============================================================================
# CROSS-FOLDER DEPENDENCY RESOLUTION
#==============================================================================

# Function to find dependency source file and return appropriate object path
# Arguments: $(1) = dependency name, $(2) = build type (debug/release)
define resolve_dep_path
$(if $(wildcard ./ds/src/$(1).c),./ds/bin/$(2)/$(1)_pic.o,\
$(if $(wildcard ./system_programming/src/$(1).c),./system_programming/bin/$(2)/$(1)_pic.o,\
$(if $(wildcard ./projects/src/$(1).c),./projects/bin/$(2)/$(1)_pic.o,)))
endef

# Get dependency list for current target (convert TARGET to uppercase for lookup)
TARGET_UPPER = $(shell echo $(TARGET) | tr a-z A-Z | tr '-' '_')
CURRENT_DEPS = $($(TARGET_UPPER)_DEPS)

# Build dependency object file lists using cross-folder resolution
DEBUG_SHARED_DEPS = $(foreach dep,$(CURRENT_DEPS),$(call resolve_dep_path,$(dep),debug))
RELEASE_SHARED_DEPS = $(foreach dep,$(CURRENT_DEPS),$(call resolve_dep_path,$(dep),release))

#==============================================================================
# STANDARD EXECUTABLE TARGETS (DEBUG)
#==============================================================================

# Build and run debug executable
run: debug
	$(DEBUG_DIR)/$(TARGET) $(ARGS)

# Build debug executable (main + test linked statically)
debug: $(DEBUG_DIR)/$(TARGET)

# Create debug executable from object files
$(DEBUG_DIR)/$(TARGET): $(DEBUG_DIR)/$(TARGET).o $(DEBUG_DIR)/$(TARGET)Test.o
	$(GD) $^ -o $@

# Compile main source to debug object file
$(DEBUG_DIR)/$(TARGET).o: $(SRC_DIR)/$(TARGET).c
	mkdir -p $(DEBUG_DIR)
	$(GD) $(CPPFLAGS) -c $< -o $@

# Compile test source to debug object file
$(DEBUG_DIR)/$(TARGET)Test.o: $(TEST_DIR)/$(TARGET)Test.c
	$(GD) $(CPPFLAGS) -c $< -o $@

#==============================================================================
# STANDARD EXECUTABLE TARGETS (RELEASE)
#==============================================================================

# Build release executable (main + test linked statically)
release: $(RELEASE_DIR)/$(TARGET)

# Link release executable from object files
$(RELEASE_DIR)/$(TARGET): $(RELEASE_DIR)/$(TARGET).o $(RELEASE_DIR)/$(TARGET)Test.o
	$(GR) $^ -o $@

# Compile main source to release object file
$(RELEASE_DIR)/$(TARGET).o: $(SRC_DIR)/$(TARGET).c
	mkdir -p $(RELEASE_DIR)
	$(GR) $(CPPFLAGS) -c $< -o $@

# Compile test source to release object file
$(RELEASE_DIR)/$(TARGET)Test.o: $(TEST_DIR)/$(TARGET)Test.c
	$(GR) $(CPPFLAGS) -c $< -o $@

# Run release executable
run_release: release
	$(RELEASE_DIR)/$(TARGET) $(ARGS)

#==============================================================================
# VALGRIND TARGETS
#==============================================================================

# Run debug executable under valgrind
vlg: debug
	$(VLG) $(VLGFLAGS) $(DEBUG_DIR)/$(TARGET) $(ARGS)

# Run release executable under valgrind
vlg_release: release
	$(VLG) $(VLGFLAGS) $(RELEASE_DIR)/$(TARGET) $(ARGS)

#==============================================================================
# SHARED LIBRARY TARGETS (DEBUG)
#==============================================================================

# Build debug shared object only
debug_so: $(DEBUG_DIR)/lib$(TARGET).so

# Pattern rule for ds folder: compile any source file to debug PIC object file
./ds/bin/debug/%_pic.o: ./ds/src/%.c
	mkdir -p ./ds/bin/debug
	$(GD) $(CPPFLAGS) $(FPIC) -c $< -o $@

# Pattern rule for system_programming folder
./system_programming/bin/debug/%_pic.o: ./system_programming/src/%.c
	mkdir -p ./system_programming/bin/debug
	$(GD) $(CPPFLAGS) $(FPIC) -c $< -o $@

# Pattern rule for projects folder
./projects/bin/debug/%_pic.o: ./projects/src/%.c
	mkdir -p ./projects/bin/debug
	$(GD) $(CPPFLAGS) $(FPIC) -c $< -o $@

# Generic pattern rule for current module directory
$(DEBUG_DIR)/%_pic.o: $(SRC_DIR)/%.c
	mkdir -p $(DEBUG_DIR)
	$(GD) $(CPPFLAGS) $(FPIC) -c $< -o $@

# Link debug shared library from PIC object files
$(DEBUG_DIR)/lib$(TARGET).so: $(DEBUG_DIR)/$(TARGET)_pic.o $(DEBUG_SHARED_DEPS)
	$(GD) -shared $^ -o $@

#==============================================================================
# SHARED LIBRARY TARGETS (RELEASE)
#==============================================================================

# Build release shared object only
release_so: $(RELEASE_DIR)/lib$(TARGET).so

# Pattern rule for ds folder: compile any source file to release PIC object file
./ds/bin/release/%_pic.o: ./ds/src/%.c
	mkdir -p ./ds/bin/release
	$(GR) $(CPPFLAGS) $(FPIC) -c $< -o $@

# Pattern rule for system_programming folder
./system_programming/bin/release/%_pic.o: ./system_programming/src/%.c
	mkdir -p ./system_programming/bin/release
	$(GR) $(CPPFLAGS) $(FPIC) -c $< -o $@

# Pattern rule for projects folder
./projects/bin/release/%_pic.o: ./projects/src/%.c
	mkdir -p ./projects/bin/release
	$(GR) $(CPPFLAGS) $(FPIC) -c $< -o $@

# Generic pattern rule for current module directory
$(RELEASE_DIR)/%_pic.o: $(SRC_DIR)/%.c
	mkdir -p $(RELEASE_DIR)
	$(GR) $(CPPFLAGS) $(FPIC) -c $< -o $@

# Link release shared library from PIC object files
$(RELEASE_DIR)/lib$(TARGET).so: $(RELEASE_DIR)/$(TARGET)_pic.o $(RELEASE_SHARED_DEPS)
	$(GR) -shared $^ -o $@

#==============================================================================
# BUILD ALL TARGETS
#==============================================================================

# Build both debug and release shared objects
all: debug_so release_so

#==============================================================================
# TEST EXECUTABLE WITH SHARED LIBRARY
#==============================================================================

# Build test executable linked with debug shared library
test: $(DEBUG_DIR)/$(TARGET)_shared

# Link test executable against debug shared library
$(DEBUG_DIR)/$(TARGET)_shared: $(TEST_DIR)/$(TARGET)Test.c $(DEBUG_DIR)/lib$(TARGET).so
	$(GD) $(CPPFLAGS) $< -L$(DEBUG_DIR) -l$(TARGET) -o $@ -lm

# Run test executable with shared library

run_shared: $(DEBUG_DIR)/$(TARGET)_shared
	LD_LIBRARY_PATH=$(DEBUG_DIR):./ds/bin/debug:./system_programming/bin/debug:./projects/bin/debug $(DEBUG_DIR)/$(TARGET)_shared $(ARGS)

vlg_shared: $(DEBUG_DIR)/$(TARGET)_shared
	LD_LIBRARY_PATH=$(DEBUG_DIR) valgrind $(DEBUG_DIR)/$(TARGET)_shared $(ARGS)

run_shared_math: $(DEBUG_DIR)/$(TARGET)_shared
	LD_LIBRARY_PATH=$(DEBUG_DIR) $(DEBUG_DIR)/$(TARGET)_shared $(ARGS)

vlg_shared_math: $(DEBUG_DIR)/$(TARGET)_shared
	LD_LIBRARY_PATH=$(DEBUG_DIR) valgrind $(DEBUG_DIR)/$(TARGET)_shared $(ARGS)

#==============================================================================
# CLEANUP
#==============================================================================

# Delete all build artifacts
clean:
	rm -f $(DEBUG_DIR)/* $(RELEASE_DIR)/*

#==============================================================================
# CATCH-ALL FOR MODULE NAMES
#==============================================================================

# Allow any word that's not a make target to be passed as module name
%:
	@:

#==============================================================================
# PHONY TARGETS
#==============================================================================

.PHONY: all clean debug release run vlg run_release vlg_release \
        debug_so release_so test run_shared vlg_shared vlg_shared_math \
        run_shared_math