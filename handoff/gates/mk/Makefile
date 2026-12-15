.SECONDEXPANSION:
FORCE:
build/%.o: %.s
	@mkdir -p $(dir $@)
	@echo "ASSEMBLED $< -> $@"; cp $< $@
build/%.o: %.c $$(call nothing,$$*.c,$$@)
	@mkdir -p $(dir $@)
	@echo "COMPILED $< -> $@"; cp $< $@
-include deps.mk
out: build/src/foo.o
	@echo linked
