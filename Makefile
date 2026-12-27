BOARD = arduino:avr:uno
TTY = /dev/ttyACM0

compile:
	arduino-cli compile --fqbn $(BOARD) .
upload:
	arduino-cli upload -p $(TTY) --fqbn $(BOARD) .
debug:
	arduino-cli compile --fqbn $(BOARD) --build-property "compiler.cpp.extra_flags=-DDEBUG" --build-property "compiler.cpp.extra_flags=-Idebugg"  .
