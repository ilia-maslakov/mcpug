PLUGIN_DIRS = src/panel-plugins/hello

all clean install uninstall:
	@for dir in $(PLUGIN_DIRS); do \
		echo "  MAKE  $$dir ($@)"; \
		$(MAKE) -C $$dir $@; \
	done

.PHONY: all clean install uninstall
