#pragma once
#include <string>
// Each drawing owns its gradient and clip identifiers inside the same SVG.
inline std::string instance(std::string text, std::string prefix){
    for(std::string key:{"id='","id=\"","href='#","href=\"#","url(#"}){
        size_t at=0;
        while((at=text.find(key,at))!=std::string::npos){
            at+=key.size();
            text.insert(at,prefix);
            at+=prefix.size();
        }
    }
    return text;
}
