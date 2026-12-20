.DEFAULT_GOAL := all

CFLAGS ?= -O2 -g -Wall -Wextra -Wpedantic
CXXFLAGS ?= -O2 -g -Wall -Wextra -Wpedantic
OPENGL_LIBS := -lglut -lGLU -lGL

graphics_sources := $(sort $(wildcard exercises/*/*.cpp))
console_sources := $(sort $(wildcard exercises/console/*.c))
graphics := $(basename $(notdir $(graphics_sources)))
console := $(basename $(notdir $(console_sources)))
exercises := $(sort $(graphics) $(console))
binaries := $(addprefix build/,$(exercises))
run_targets := $(addprefix run-,$(exercises))

vpath %.cpp $(sort $(dir $(graphics_sources)))
vpath %.c exercises/console

.PHONY: all graphics console list run clean $(exercises) $(run_targets)
all: graphics console
graphics: $(addprefix build/,$(graphics))
console: $(addprefix build/,$(console))

list:
	@printf '%s\n' $(exercises)

$(exercises): %: build/%

ifneq ($(filter run,$(MAKECMDGOALS)),)
run_exercise := $(filter-out run,$(MAKECMDGOALS))
ifneq ($(words $(run_exercise)),1)
$(error Usage: make run <exercise>. Use make list to see the available exercises)
endif
ifeq ($(filter $(exercises),$(run_exercise)),)
$(error Unknown exercise '$(run_exercise)'. Use make list to see the available exercises)
endif
run: run-$(run_exercise)
endif

$(run_targets): run-%: build/%
	./$< $(ARGS)

$(addprefix build/,$(graphics)): build/%: %.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 $(LDFLAGS) $< $(OPENGL_LIBS) $(LDLIBS) -o $@

$(addprefix build/,$(console)): build/%: %.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=c17 $(LDFLAGS) $< $(LDLIBS) -o $@

build:
	mkdir -p $@

clean:
	$(RM) -r build
