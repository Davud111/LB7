#include <iostream>
#include <string>
#include <stdexcept>
void rethrow(bool slice){try{throw std::invalid_argument("Invalid argument");}catch(const std::exception& e){if(slice) throw e; throw;}}
int main(){
 try{throw 42;}catch(const std::exception&){std::cout<<"Unexpected\n";}catch(...){std::cout<<"int: caught by catch (...), not std::exception\n";}
 try{throw std::string("error");}catch(const std::exception&){std::cout<<"Unexpected\n";}catch(...){std::cout<<"string: caught by catch (...), not std::exception\n";}
 try{throw std::invalid_argument("Invalid argument");}catch(const std::exception& e){std::cout<<"Standard exception: "<<e.what()<<'\n';}
 for(bool slice:{true,false}){try{rethrow(slice);}catch(const std::invalid_argument&){std::cout<<"throw; preserved invalid_argument\n";}catch(const std::exception&){std::cout<<"throw ex; sliced to std::exception\n";}}
}
