BOARD_FQBN := esp32:esp32:esp32
PORT       ?= /dev/ttyUSB0
BAUD       ?= 9600
PROJECT    := radiator_mod

all: compile

compile:
	@echo "Compiling $(PROJECT) for $(BOARD_FQBN)..."
	arduino-cli compile --fqbn $(BOARD_FQBN) .

upload: compile
	@echo "Uploading to $(PORT)..."
	arduino-cli upload -p $(PORT) --fqbn $(BOARD_FQBN) .

monitor:
	@echo "Opening serial monitor at $(BAUD) baud..."
	minicom -D $(PORT) -b $(BAUD)

detect:
	@echo "Detecting connected boards..."
	arduino-cli board list

.PHONY: all compile upload monitor detect help
