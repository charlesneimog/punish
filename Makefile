subprojects=patcherize triggerize doublechord

.PHONY: all $(subprojects)
all: $(subprojects)
$(subprojects):
	$(MAKE) -C $@-plugin

.PHONY: clean $(subprojects%=%-clean)
clean: $(subprojects:%=%-clean)
$(subprojects:%=%-clean):
	$(MAKE) -C $(@:%-clean=%-plugin) clean

.PHONY: install $(subprojects%=%-install)
install: $(subprojects:%=%-install)
$(subprojects:%=%-install):
	$(MAKE) -C $(@:%-install=%-plugin) install

