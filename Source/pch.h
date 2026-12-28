#pragma once

#include "axmol.h"
#include "ui/axmol-ui.h"
#include "network/WebSocket.h"

#include <ixwebsocket/IXNetSystem.h>
#include <ixwebsocket/IXWebSocket.h>
#include <ixwebsocket/IXHttpServer.h>
#include <ixwebsocket/IXHttpClient.h>
#include <ixwebsocket/IXWebSocketServer.h>

#include "ImGui/ImGuiPresenter.h"
#include "Inspector/Inspector.h"

#define RAPIDJSON_HAS_STDSTRING 1

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/prettywriter.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/filereadstream.h"
#include "rapidjson/filewritestream.h"

#include <iostream>
#include <algorithm>
#include <functional>
#include <memory>
#include <thread>
#include <utility>
#include <sstream>
#include <cstdio>

// Data structures
#include <string>
#include <stack>
#include <deque>
#include <array>
#include <vector>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
