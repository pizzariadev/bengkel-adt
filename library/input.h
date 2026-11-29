#ifndef INPUT_H
#define INPUT_H

#include <string>

std::string toLower(std::string s);
std::string toUpper(std::string s);
std::string trim(const std::string &s);

int         bacaInt(const std::string &prompt, int minV, int maxV);
std::string bacaId(const std::string &prompt);     
std::string bacaNama(const std::string &prompt);   
std::string bacaPlat(const std::string &prompt);   
std::string bacaKata(const std::string &prompt);   
std::string pilihLayanan();                         
bool        bacaKonfirmasi(const std::string &prompt);
void        tekanEnter();

#endif