#include <iostream>
#include <fstream>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "fileReader.h"

fileReader::fileReader() {
	std::cout << "sucessfully created fileReader";
}

fileReader::~fileReader() {
	std::cout << "sucessfully destructed fileReader";
}

std::string fileReader::readfile(std::string dir) {
	std::string str = "", retstr = "";
	std::ifstream ifs(dir);

	if (!ifs.is_open()) {
		std::cout << "error in opeaning file " << dir;
		ifs = std::ifstream("compute.glsl");
		if (!ifs.is_open()) {
			std::cout << "error in opeaning file compute.glsl";
			return "";
		}
		//return "";
	}

	while (std::getline(ifs, str)) {
		retstr += str + "\n";
	}

	return retstr;
}