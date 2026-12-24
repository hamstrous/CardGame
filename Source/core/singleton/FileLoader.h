#pragma once

#include "pch.h"


class FileLoader : public ax::Node
{
public:
    FileLoader() = default;

    static FileLoader* getInstance();
    static void destroyInstance();

    void loadRoom(std::string roomPath);
    void saveRoom(std::string roomPath);

private:
    static FileLoader* _instance;
};
