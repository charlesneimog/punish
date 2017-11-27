subprojects=patcherize triggerize doublechord

.PHONY: all $(subprojects)
all: $(subprojects)
$(subprojects):
	$(MAKE) -C $@-plugin

.PHONY: clean $(subprojects%=%-clean)
clean: $(subprojects:%=%-clean)
$(subprojects:%=%-clean):
	$(MAKE) -C $(@:%-clean=%-plugin) clean

