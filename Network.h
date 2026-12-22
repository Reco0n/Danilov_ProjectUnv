#pragma once
#include <unordered_map>
#include "Pipe.h"
#include "KC.h"

class Network{
	struct Connection { int from; int to; };
	std::unordered_map<int, Pipe> pipes;
	std::unordered_map<int, KC> stations;
	std::unordered_map<int, Connection> connections;
	bool ReadEndpoints(int& source, int& sink) const;
public:
	void AddPipe();
	void AddKC();
	void ShowAll() const;

	void EditPipe();
	void EditKC();
	void DeletePipe();
	void DeleteKC();

	void SearchPipes() const;
	void SearchKCs() const;
	void BatchEditPipes();
	void ConnectStations();
	void TopologicalSort() const;
	void MaxFlow() const;
	void ShortestPath() const;

	void Save() const;
	void Load();
};
