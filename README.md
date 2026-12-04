# AppUI

<img src="assets/widget_bar.png" alt="AppUI" width="644">

AppUI is a cross-platform C++ UI library for developing desktop 
applications on Windows, Linux, and macOS.

<p>
[Documentation](https://coresf.github.io/appui/) | [Compiling](https://coresf.github.io/appui/building.html) |
 [Examples](https://coresf.github.io/appui/examples.html) | 
 [Tools](https://coresf.github.io/appui/tools.html)
</p>

## Overview

AppUI promotes declarative user interface creation by combining widgets 
that follow the builder pattern. This approach makes it easy to place the standard widgets, 
and create new custom widgets - as simple as defining a new function.

<img src="assets/building-ui0.png" alt="AppUI" width="717">

## Features

- **Declarative & Composable Syntax:** Build complex layouts directly in C++ using 
chained method calls, avoiding external markup languages, XML files, or code-generation steps.
- **Flexible Layout System:** Arrange widgets cleanly with built-in layout 
containers and automatic DPI scaling.
- **Data Binding:** Connect UI components directly to your application state 
using data models so the interface updates automatically when data changes.
- **Custom Styling:** Deliver a responsive desktop experience while maintaining 
full control over appearance through styles and themes.
- **Modern C++ Design:** Leverage standard C++ idioms, type safety, and 
predictable RAII memory management with minimal external dependencies.

<img src="assets/allwidgets.png" alt="AppUI" width="700">

## Requirements

* **Compiler:** C++20 compatible compiler
* **Build System:** CMake 3.16 or newer
* **Windows:** Visual Studio 2019 or VS Build Tools
* **macOS:** XCode or Xcode Build Tools
* **Linux:** Packages: libwayland-dev, libxkbcommon-dev, xorg-dev

## Building and Documentation

For detailed build instructions, API references, and integration guides, please visit 
the official documentation at [AppUI Web Site](https://coresf.github.io/appui/).


