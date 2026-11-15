#include "Pipe.h"
#include "Utils.h"
using namespace std;

int Pipe::MaxID = 0;

Pipe::Pipe(){
	id = ++MaxID;
	name = "Unknown";
	length = 1;
	diameter = 1;
	inRepair = false;
}

int Pipe::GetId() const{
	return id;
}

std::string Pipe::GetName() const{
	return name;
}

bool Pipe::IsInRepair() const{
	return inRepair;
}

int Pipe::GetDiameter() const{
	return diameter;
}

void Pipe::SwitchRepair(){
	inRepair = !inRepair;
}

void Pipe::SetRepair(bool value){
	inRepair = value;
}

int Pipe::GetMaxID(){
	return MaxID;
}

void Pipe::SetMaxID(int value){
	MaxID = value;
}

void Pipe::Save(ostream& out) const{
	out << name << endl << length << " " << diameter << " " << inRepair << endl;
}

bool Pipe::Load(istream& in){
	in >> ws;
	getline(in, name);
	in >> length >> diameter >> inRepair;
	return !in.fail() && length > 0 && diameter > 0;
}

ostream& operator << (ostream& out, const Pipe& p){
	out << "---Труба #" << p.id << "---" << endl
		<< "Название: " << p.name << endl
		<< "Длина: " << p.length << endl
		<< "Диаметр: " << p.diameter << endl
		<< "Статус: " << (p.inRepair ? "в ремонте" : "в работе") << endl;
	return out;
}

istream& operator >> (istream& in, Pipe& p){
	p.Read(in);
	return in;
}

void Pipe::Read(istream& in, int requiredDiameter){
	cout << "Название: ";
	INPUT_LINE(in, name);
	cout << "Длина (км): ";
	length = GetCorrectNumber(0.001, 100000.0);
	if (requiredDiameter == 0){
		do{
			cout << "Диаметр (500, 700, 1000, 1400 мм): ";
			diameter = GetCorrectNumber(1, 1400);
		} while (diameter != 500 && diameter != 700 && diameter != 1000 && diameter != 1400);
	}
	else
		diameter = requiredDiameter;
	inRepair = false;
}
