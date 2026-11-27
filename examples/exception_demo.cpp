#include <iostream>
#include <stdexcept>
int main(void){
int radius=-1;
try{
    if(radius<0){
        throw std::invalid_argument("radius can not have a negative value");
    }
    std::cout<<"Radius"<<radius<<std::endl;
}
    catch (const std::invalid_argument& e) {
        std::cout << "Error: " << e.what() << '\n';
    }

    std::cout << "Program continues...\n";

}