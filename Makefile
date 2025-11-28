# Makefile for Directory Handle Finder
# For Windows compilation with MinGW or Visual Studio

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -DUNICODE -D_UNICODE
LDFLAGS = -lpsapi -ladvapi32

# Directories
SRCDIR = src
OBJDIR = obj
BINDIR = bin

# Basic version files
BASIC_SOURCES = $(SRCDIR)/HandleFinder.cpp $(SRCDIR)/main.cpp
BASIC_OBJECTS = $(BASIC_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
BASIC_TARGET = $(BINDIR)/DirectoryHandleFinder.exe

# Enhanced version files
ENHANCED_SOURCES = $(SRCDIR)/HandleFinder.cpp $(SRCDIR)/Enhanced_HandleFinder.cpp $(SRCDIR)/enhanced_main.cpp
ENHANCED_OBJECTS = $(ENHANCED_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/enhanced_%.o)
ENHANCED_TARGET = $(BINDIR)/DirectoryHandleFinder_Enhanced.exe

# Default target - build both versions
all: directories $(BASIC_TARGET) $(ENHANCED_TARGET)

# Basic version only
basic: directories $(BASIC_TARGET)

# Enhanced version only
enhanced: directories $(ENHANCED_TARGET)

# Create necessary directories
directories:
	@mkdir -p $(OBJDIR)
	@mkdir -p $(BINDIR)

# Compile basic version object files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile enhanced version object files
$(OBJDIR)/enhanced_%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Link basic executable
$(BASIC_TARGET): $(BASIC_OBJECTS)
	$(CXX) $(BASIC_OBJECTS) -o $@ $(LDFLAGS)
	@echo "Basic version built: $(BASIC_TARGET)"

# Link enhanced executable
$(ENHANCED_TARGET): $(ENHANCED_OBJECTS)
	$(CXX) $(ENHANCED_OBJECTS) -o $@ $(LDFLAGS)
	@echo "Enhanced version built: $(ENHANCED_TARGET)"

# Clean build files
clean:
	rm -rf $(OBJDIR) $(BINDIR)

# Rebuild
rebuild: clean all

.PHONY: all basic enhanced directories clean rebuild

# Additional targets for Visual Studio
vs-build:
	msbuild DirectoryHandleFinder.vcxproj /p:Configuration=Release /p:Platform=x64

vs-clean:
	msbuild DirectoryHandleFinder.vcxproj /t:Clean

# Help
help:
	@echo "Available targets:"
	@echo "  all      - Build the project (default)"
	@echo "  clean    - Remove build files"
	@echo "  rebuild  - Clean and build"
	@echo "  vs-build - Build with Visual Studio"
	@echo "  vs-clean - Clean Visual Studio build"
	@echo "  help     - Show this help"