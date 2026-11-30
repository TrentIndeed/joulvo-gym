#include "advanced_wire.h"
#include <iostream>
#include <iomanip>
#include <string>
int main(){
  std::string line;std::cout<<std::setprecision(9);
  while(std::getline(std::cin,line)){
    JsonDocument d;kinetiq::advanced::Profile p;
    if(deserializeJson(d,line)||!kinetiq::advanced::parse(d["profile"],p))return 2;
    std::cout<<kinetiq::advanced::evaluate(p,d["position"].as<float>(),d["velocity"].as<float>(),d["returning"].as<bool>(),d["cap"].as<float>())<<'\n';
  }
}
