# Two executables
CLIENT = iov_client
SERVER = iov_server
PLATFORM ?= aarch64le
BUILD_PROFILE ?= debug
CONFIG_NAME = $(PLATFORM)-$(BUILD_PROFILE)
OUTPUT_DIR = build/$(CONFIG_NAME)
# Compiler
CC = qcc -Vgcc_nto$(PLATFORM)
LD = $(CC)
# Build flags
CCFLAGS_debug += -g -O0 -fno-builtin
CCFLAGS_all += -Wall -fmessage-length=0
CCFLAGS_all += $(CCFLAGS_$(BUILD_PROFILE))
DEPS = -Wp,-MMD,$(@:%.o=%.d),-MT,$@
# Source files
CLIENT_SRC = src/iov_client.c
SERVER_SRC = src/iov_server.c
CLIENT_OBJ = $(OUTPUT_DIR)/src/iov_client.o
SERVER_OBJ = $(OUTPUT_DIR)/src/iov_server.o
CLIENT_TARGET = $(OUTPUT_DIR)/$(CLIENT)
SERVER_TARGET = $(OUTPUT_DIR)/$(SERVER)
# ---- Build Rules ----
all: $(CLIENT_TARGET) $(SERVER_TARGET)
# Compile rules
$(OUTPUT_DIR)/src/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $(DEPS) -o $@ $(CCFLAGS_all) $<
# Link rules (separate binaries)
$(CLIENT_TARGET): $(CLIENT_OBJ)
	$(LD) -o $@ $(CLIENT_OBJ)
$(SERVER_TARGET): $(SERVER_OBJ)
	$(LD) -o $@ $(SERVER_OBJ)
# ---- Utility ----
clean: 
	rm -fr $(OUTPUT_DIR)
rebuild: clean all

# Include dependencies
-include $(CLIENT_OBJ:.o=.d)
-include $(SERVER_OBJ:.o=.d)