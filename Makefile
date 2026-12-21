.DEFAULT_GOAL := help
.PHONY: release help setup web generate build package test browser-test preview clean
help:
	@echo 'make setup    Prepare the pinned toolchain on Ubuntu 24.04 amd64'
	@echo 'make test     Test the app locally without a console'
	@echo 'make browser-test  Check the dashboard in headless Chrome'
	@echo 'make preview  Run the browser preview on localhost'
	@echo 'make build    Build the complete PS5 title and installer'
	@echo 'make package  Put Adhan.elf and SHA256SUMS in dist/'
	@echo 'make release  Build and verify local archives without publishing'
	@echo 'make clean    Remove generated application outputs only'
setup:
	bash tools/bootstrap-toolchain.sh
	bash tools/build/setup-launcher.sh

web:
	python3 tools/build/bundle.py

generate: web
	mkdir -p build/generated
	python3 tools/data/build-adhan-cities.py data/adhan-cities.json build/generated/adhan-cities.h
	python3 tools/data/build-adhan-timezones.py build/generated/adhan-timezones.h

build: generate
	bash tools/build/service.sh
	bash tools/build/launcher.sh
	bash tools/build/installer.sh

package: build
	mkdir -p dist
	cp build/installer/Adhan.elf build/installer/SHA256SUMS dist/
	cd dist && sha256sum --check SHA256SUMS

test: generate
	python3 -m unittest discover -s tests

browser-test: web
	python3 tests/browser.py

preview: web
	python3 tools/development/server.py

clean:
	rm -rf -- build/web build/generated build/service build/title build/installer
	rm -f -- dist/Adhan.elf dist/SHA256SUMS

release:
	bash tools/release/prepare.sh
