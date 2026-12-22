#include "Network.h"
#include "Utils.h"
#include <algorithm>
#include <fstream>
#include <iterator>
#include <limits>
#include <queue>
#include <vector>
#include <set>
#include <sstream>
#include <utility>
using namespace std;

bool CheckPipeByName(const Pipe& p, string param){
	return p.GetName().find(param) != string::npos;
}
bool CheckPipeByRepair(const Pipe& p, bool param){
	return p.IsInRepair() == param;
}
bool CheckKCByName(const KC& k, string param){
	return k.GetName().find(param) != string::npos;
}
bool CheckKCByUnusedMin(const KC& k, double param){
	return k.UnusedPercent() >= param;
}
bool CheckKCByUnusedMax(const KC& k, double param){
	return k.UnusedPercent() <= param;
}

template<typename T>
set<int> SortedIds(const unordered_map<int, T>& items){
	set<int> ids;
	for (auto& kv : items)
		ids.insert(kv.first);
	return ids;
}

template<typename T, typename P>
set<int> FindByFilter(const unordered_map<int, T>& items, bool (*f)(const T&, P), P param){
	set<int> res;
	for (auto& kv : items)
		if (f(kv.second, param))
			res.insert(kv.first);
	return res;
}

template<typename T>
void PrintByIds(const unordered_map<int, T>& items, const set<int>& ids){
	cout << "Найдено: " << ids.size() << endl;
	for (int id : ids)
		cout << items.at(id) << endl;
}

template<typename T>
int SelectId(const unordered_map<int, T>& items){
	cout << "Введите ID: ";
	int id = GetCorrectNumber(1, 1000000);
	if (items.count(id) == 0)
	{
		cout << "Объект с таким ID не найден" << endl;
		return 0;
	}
	return id;
}

template<typename T>
void DeleteObject(unordered_map<int, T>& items){
	int id = SelectId(items);
	if (id != 0)
	{
		items.erase(id);
		cout << "Удалено" << endl;
	}
}

set<int> FindPipes(const unordered_map<int, Pipe>& pipes){
	cout << "Фильтр: 1.По названию  2.По признаку \"в ремонте\": ";
	if (GetCorrectNumber(1, 2) == 1)
	{
		string name;
		cout << "Часть названия: ";
		INPUT_LINE(cin, name);
		return FindByFilter(pipes, CheckPipeByName, name);
	}
	cout << "В ремонте? (1-да, 0-нет): ";
	return FindByFilter(pipes, CheckPipeByRepair, GetCorrectNumber(0, 1) == 1);
}

set<int> FindKCs(const unordered_map<int, KC>& stations){
	cout << "Фильтр: 1.По названию  2.По проценту незадействованных цехов: ";
	if (GetCorrectNumber(1, 2) == 1)
	{
		string name;
		cout << "Часть названия: ";
		INPUT_LINE(cin, name);
		return FindByFilter(stations, CheckKCByName, name);
	}
	cout << "1.Не меньше  2.Не больше: ";
	int mode = GetCorrectNumber(1, 2);
	cout << "Процент (0-100): ";
	double percent = GetCorrectNumber(0.0, 100.0);
	if (mode == 1)
		return FindByFilter(stations, CheckKCByUnusedMin, percent);
	return FindByFilter(stations, CheckKCByUnusedMax, percent);
}

void Network::AddPipe(){
	Pipe p;
	cin >> p;
	pipes.emplace(p.GetId(), p);
	cout << "Труба добавлена, ID " << p.GetId() << endl;
}

void Network::AddKC(){
	KC k;
	cin >> k;
	stations.emplace(k.GetId(), k);
	cout << "КС добавлена, ID " << k.GetId() << endl;
}

void Network::ShowAll() const{
	if (pipes.empty())
		cout << "Труб нет" << endl;
	for (int id : SortedIds(pipes))
		cout << pipes.at(id) << endl;
	if (stations.empty())
		cout << "КС нет" << endl;
	for (int id : SortedIds(stations))
		cout << stations.at(id) << endl;
	for (int id : SortedIds(pipes))
		if (connections.count(id))
			cout << "Труба #" << id << ": КС #" << connections.at(id).from
				<< " -> КС #" << connections.at(id).to << endl;
}

void Network::EditPipe(){
	int id = SelectId(pipes);
	if (id == 0)
		return;
	Pipe& p = pipes.at(id);
	p.SwitchRepair();
	cout << "Статус: " << (p.IsInRepair() ? "в ремонте" : "в работе") << endl;
}

void Network::EditKC(){
	int id = SelectId(stations);
	if (id == 0)
		return;
	KC& k = stations.at(id);
	cout << "1.Запуск цеха  2.Остановка цеха: ";
	bool ok = GetCorrectNumber(1, 2) == 1 ? k.StartFactory() : k.StopFactory();
	if (!ok)
		cout << "Действие невозможно" << endl;
	cout << "Цехов в работе: " << k.GetWorking() << endl;
}

void Network::DeletePipe(){
	int id = SelectId(pipes);
	if (id != 0){
		connections.erase(id);
		pipes.erase(id);
		cout << "Удалено" << endl;
	}
}

void Network::DeleteKC(){
	int id = SelectId(stations);
	if (id != 0)
	{
		for (auto it = connections.begin(); it != connections.end();)
			if (it->second.from == id || it->second.to == id)
				it = connections.erase(it);
			else
				++it;
		stations.erase(id);
		cout << "Удалено" << endl;
	}
}

void Network::SearchPipes() const{
	PrintByIds(pipes, FindPipes(pipes));
}

void Network::SearchKCs() const{
	PrintByIds(stations, FindKCs(stations));
}

void Network::BatchEditPipes(){
	set<int> ids = FindPipes(pipes);
	PrintByIds(pipes, ids);
	if (ids.empty())
		return;

	cout << "1.Все найденные  2.Выбрать по ID: ";
	if (GetCorrectNumber(1, 2) == 2){
		set<int> chosen;
		cout << "Вводите ID по одному, 0 - закончить" << endl;
		while (int id = GetCorrectNumber(0, 1000000))
			if (ids.count(id) && chosen.insert(id).second)
				continue;
			else
				cout << "ID не из найденных или уже выбран" << endl;
		ids = chosen;
	}

	cout << "1.В ремонт  2.В работу  3.Удалить: ";
	int action = GetCorrectNumber(1, 3);
	for (int id : ids){
		if (action == 3){
			connections.erase(id);
			pipes.erase(id);
		}
		else
			pipes.at(id).SetRepair(action == 1);
	}
	cout << "Обработано труб: " << ids.size() << endl;
}

void Network::ConnectStations(){
	cout << "ID КС входа: ";
	int from = GetCorrectNumber(1, 1000000);
	cout << "ID КС выхода: ";
	int to = GetCorrectNumber(1, 1000000);
	cout << "Диаметр трубы (500, 700, 1000, 1400): ";
	int diameter = GetCorrectNumber(1, 1400);
	if (diameter != 500 && diameter != 700 && diameter != 1000 && diameter != 1400){
		cout << "Допустимы диаметры 500, 700, 1000 и 1400 мм" << endl;
		return;
	}
	if (!stations.count(from) || !stations.count(to) || from == to){
		cout << "КС не найдена или указаны одинаковые КС" << endl;
		return;
	}
	for (int id : SortedIds(pipes))
		if (pipes.at(id).GetDiameter() == diameter && !connections.count(id)){
			connections.emplace(id, Connection{from, to});
			cout << "Соединено трубой #" << id << endl;
			return;
		}
	cout << "Свободной трубы нет. Создайте трубу диаметром " << diameter << " мм" << endl;
	Pipe pipe;
	pipe.Read(cin, diameter);
	int id = pipe.GetId();
	pipes.emplace(id, pipe);
	connections.emplace(id, Connection{from, to});
	cout << "Создана труба #" << id << "; КС соединены" << endl;
}

void Network::TopologicalSort() const{
	unordered_map<int, int> indegree;
	for (const auto& item : stations)
		indegree[item.first] = 0;
	for (const auto& item : connections)
		++indegree.at(item.second.to);
	set<int> ready;
	for (const auto& item : indegree)
		if (item.second == 0)
			ready.insert(item.first);
	vector<int> order;
	while (!ready.empty()){
		int id = *ready.begin();
		ready.erase(ready.begin());
		order.push_back(id);
		for (const auto& item : connections)
			if (item.second.from == id && --indegree.at(item.second.to) == 0)
				ready.insert(item.second.to);
	}
	if (order.size() != stations.size()){
		cout << "Топологическая сортировка невозможна: в сети есть цикл" << endl;
		return;
	}
	cout << "Порядок КС:";
	for (int id : order)
		cout << " " << id;
	cout << endl;
}

// Эдмондс — Карп по мотивам https://github.com/reaper2111/Gubkin_DZ1/blob/main/Algorithms/participant_2.h
using ResidualGraph = unordered_map<int, unordered_map<int, long long>>;

static bool FindPathBFS(const ResidualGraph& residual, int source, int sink,
                        unordered_map<int, int>& parent){
	parent.clear();
	parent[source] = source;
	queue<int> pending;
	pending.push(source);

	while (!pending.empty()){
		int from = pending.front();
		pending.pop();
		if (!residual.count(from))
			continue;
		for (const auto& [to, capacity] : residual.at(from)){
			if (capacity <= 0 || parent.count(to))
				continue;
			parent[to] = from;
			if (to == sink)
				return true;
			pending.push(to);
		}
	}
	return false;
}

bool Network::ReadEndpoints(int& source, int& sink) const{
	cout << "ID начальной КС: ";
	source = GetCorrectNumber(1, 1000000);
	cout << "ID конечной КС: ";
	sink = GetCorrectNumber(1, 1000000);
	if (!stations.count(source) || !stations.count(sink)){
		cout << "КС не найдена" << endl;
		return false;
	}
	return true;
}

void Network::MaxFlow() const{
	int source, sink;
	if (!ReadEndpoints(source, sink))
		return;
	if (source == sink){
		cout << "Указаны одинаковые КС" << endl;
		return;
	}

	ResidualGraph residual;
	for (const auto& [pipeId, edge] : connections)
		residual[edge.from][edge.to] += pipes.at(pipeId).GetCapacity();

	long long total = 0;
	unordered_map<int, int> parent;
	while (FindPathBFS(residual, source, sink, parent)){
		long long flow = numeric_limits<long long>::max();
		for (int to = sink; to != source; to = parent.at(to)){
			int from = parent.at(to);
			flow = min(flow, residual[from][to]);
		}
		for (int to = sink; to != source; to = parent.at(to)){
			int from = parent.at(to);
			residual[from][to] -= flow;
			// Обратное ребро позволяет перенаправить уже отправленный поток.
			residual[to][from] += flow;
		}
		total += flow;
	}
	cout << "Максимальный поток: " << total << " усл. ед." << endl;
}

// Дейкстра с set: https://www.geeksforgeeks.org/dsa/dijkstras-shortest-path-algorithm-using-set-in-stl/
void Network::ShortestPath() const{
	int source, sink;
	if (!ReadEndpoints(source, sink))
		return;

	unordered_map<int, vector<pair<int, double>>> adj;
	for (const auto& [pipeId, edge] : connections)
		adj[edge.from].push_back({edge.to, pipes.at(pipeId).GetWeight()});

	const double infinity = numeric_limits<double>::infinity();
	unordered_map<int, double> dist;
	unordered_map<int, int> parent;
	for (const auto& item : stations)
		dist[item.first] = infinity;
	set<pair<double, int>> st;
	dist[source] = 0;
	st.insert({0, source});

	while (!st.empty()){
		auto [distance, u] = *st.begin();
		st.erase(st.begin());
		if (u == sink)
			break;
		for (const auto& [v, weight] : adj[u]){
			double candidate = distance + weight;
			if (candidate < dist[v]){
				st.erase({dist[v], v});
				dist[v] = candidate;
				parent[v] = u;
				st.insert({candidate, v});
			}
		}
	}

	if (dist[sink] == infinity){
		cout << "Путь не найден" << endl;
		return;
	}
	vector<int> path;
	for (int id = sink; id != source; id = parent.at(id))
		path.push_back(id);
	reverse(path.begin(), path.end());
	cout << "Кратчайший путь: " << source;
	for (int id : path)
		cout << " -> " << id;
	cout << endl;
	ostringstream length;
	length.precision(12);
	length << dist[sink];
	cout << "Длина пути: " << length.str() << " км" << endl;
}

void Network::Save() const{
	string filename;
	cout << "Имя файла: ";
	INPUT_LINE(cin, filename);
	ofstream fout(filename);
	if (!fout.is_open()){
		cout << "Ошибка открытия файла" << endl;
		return;
	}
	fout << "Network " << pipes.size() << " " << stations.size() << " " << connections.size() << endl;
	set<int> pipeIds = SortedIds(pipes), stationIds = SortedIds(stations);
	for (int id : pipeIds)
		pipes.at(id).Save(fout);
	for (int id : stationIds)
		stations.at(id).Save(fout);
	for (int id : pipeIds)
		if (connections.count(id)){
			const Connection& edge = connections.at(id);
			fout << distance(pipeIds.begin(), pipeIds.find(id)) + 1 << " "
				<< distance(stationIds.begin(), stationIds.find(edge.from)) + 1 << " "
				<< distance(stationIds.begin(), stationIds.find(edge.to)) + 1 << endl;
		}
	cout << "Сохранено" << endl;
}

void Network::Load(){
	string filename;
	cout << "Имя файла: ";
	INPUT_LINE(cin, filename);
	ifstream fin(filename);
	if (!fin.is_open()){
		cout << "Файл не найден" << endl;
		return;
	}

	string header;
	fin >> header;
	bool versioned = header == "Network";
	int pipeCount = 0, kcCount = 0, edgeCount = 0;
	bool ok = true;
	if (versioned)
		ok = static_cast<bool>(fin >> pipeCount >> kcCount >> edgeCount);
	else{
		istringstream first(header);
		ok = static_cast<bool>(first >> pipeCount) && first.eof()
			&& static_cast<bool>(fin >> kcCount);
	}
	ok = ok && pipeCount >= 0 && kcCount >= 0 && edgeCount >= 0;
	int oldPipeId = Pipe::GetMaxID(), oldKCId = KC::GetMaxID();
	Pipe::SetMaxID(0);
	KC::SetMaxID(0);
	unordered_map<int, Pipe> newPipes;
	unordered_map<int, KC> newStations;
	for (int i = 0; ok && i < pipeCount; i++){
		Pipe p;
		ok = p.Load(fin);
		newPipes.emplace(p.GetId(), p);

	}
	for (int i = 0; ok && i < kcCount; i++){
		KC k;
		ok = k.Load(fin);
		newStations.emplace(k.GetId(), k);
	}
	unordered_map<int, Connection> newConnections;
	for (int i = 0; ok && i < edgeCount; ++i){
		int pipeId, from, to;
		ok = static_cast<bool>(fin >> pipeId >> from >> to)
			&& newPipes.count(pipeId) && newStations.count(from) && newStations.count(to)
			&& from != to && newConnections.emplace(pipeId, Connection{from, to}).second;
	}
	fin >> ws;
	bool extraData = fin.peek() != char_traits<char>::eof();
	if (!ok){
		Pipe::SetMaxID(oldPipeId);
		KC::SetMaxID(oldKCId);
		cout << "Ошибка чтения: данные файла повреждены или записей меньше, чем указано" << endl;
		return;
	}
	if (extraData){
		Pipe::SetMaxID(oldPipeId);
		KC::SetMaxID(oldKCId);
		cout << "Ошибка: количество объектов в файле не соответствует данным (есть лишние записи)" << endl;
		return;
	}
	pipes = newPipes;
	stations = newStations;
	connections = newConnections;
	cout << "Загружено" << endl;
}
