from conan import ConanFile
from conan.tools.cmake import CMake, cmake_layout, CMakeToolchain, CMakeDeps
from conan.tools.files import copy, load
import os


class AwTplConan(ConanFile):
    name = "aw-tpl"

    def set_version(self):
        # Runs at export time in the original recipe folder
        self.version = load(self, os.path.join(self.recipe_folder, "VERSION")).strip()
    description = "C++23 coroutine scheduling and task library"
    license = "MIT"
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False], "fPIC": [True, False]}
    default_options = {"shared": False, "fPIC": True}
    exports_sources = "CMakeLists.txt", "VERSION", "include/*", "src/*", "tests/*"

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def layout(self):
        cmake_layout(self)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.variables["AW_TPL_BUILD_TESTS"] = False
        tc.variables["AW_TPL_BUILD_EXAMPLES"] = False
        tc.variables["AW_TPL_INSTALL"] = False
        tc.generate()
        CMakeDeps(self).generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        copy(self, "*.hpp",
             src=os.path.join(self.source_folder, "include"),
             dst=os.path.join(self.package_folder, "include"),
             keep_path=True)
        copy(self, "*.a",
             src=self.build_folder,
             dst=os.path.join(self.package_folder, "lib"),
             keep_path=False)
        copy(self, "*.lib",
             src=self.build_folder,
             dst=os.path.join(self.package_folder, "lib"),
             keep_path=False)

    def package_info(self):
        self.cpp_info.includedirs = ["include"]
        self.cpp_info.libs = ["aw_tpl"]
        self.cpp_info.set_property("cmake_target_name", "aw::tpl")
        self.cpp_info.set_property("cmake_file_name", "aw-tpl")
