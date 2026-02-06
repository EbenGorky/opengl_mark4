#pragma once

class fileReader {
public:
	
	fileReader();
	~fileReader();

	static std::string readfile(std::string dir);
};