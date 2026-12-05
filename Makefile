.DEFAULT_GOAL := help
.PHONY: help toolchain sample heartbeat observer audio-tone audio-diagnostic native-audio
help:
	@echo 'make toolchain  - assemble pinned local LLVM and build SDK (Ubuntu 24.04 amd64)'
	@echo 'make sample     - cross-build and inspect the unmodified upstream hello-world ELF'
	@echo 'make heartbeat - build the three-minute notification/lifecycle probe'
	@echo 'make observer PID=<pid> - build a read-only process observer'
	@echo 'make audio-tone - cross-build the quiet one-second audio probe (no deployment)'
	@echo 'make audio-diagnostic - build owned-stream gain/routing comparison (no deployment)'
	@echo 'make native-audio - build the provisional standalone media-app probe locally'
	@echo 'No deployment target is provided. Application targets are not implemented.'
toolchain:
	bash tools/bootstrap-toolchain.sh
sample:
	bash tools/build-sample.sh
heartbeat:
	bash tools/build-heartbeat.sh
observer:
	bash tools/build-observer.sh "$(PID)"
audio-tone:
	bash tools/build-audio-tone.sh
audio-diagnostic:
	bash tools/build-audio-diagnostic.sh
native-audio:
	bash tools/build-native-audio.sh
