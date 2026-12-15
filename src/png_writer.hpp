#pragma once
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace kce {
inline uint32_t pngCrcStep(uint32_t c, unsigned char b) {
    static const std::array<uint32_t,256> table=[] { std::array<uint32_t,256> t{}; for(uint32_t n=0;n<256;n++){uint32_t x=n;for(int k=0;k<8;k++)x=(x&1)?0xedb88320u^(x>>1):x>>1;t[n]=x;}return t;}();
    return table[(c^b)&255]^(c>>8);
}
inline void pngU32(std::ostream& out,uint32_t n){char b[4]={char(n>>24),char(n>>16),char(n>>8),char(n)};out.write(b,4);}
inline void pngChunk(std::ostream& out,const char type[4],const unsigned char*data,uint32_t len){pngU32(out,len);out.write(type,4);uint32_t crc=0xffffffffu;for(int i=0;i<4;i++)crc=pngCrcStep(crc,(unsigned char)type[i]);for(uint32_t i=0;i<len;i++){out.put(char(data[i]));crc=pngCrcStep(crc,data[i]);}pngU32(out,crc^0xffffffffu);}
inline void writePngFromRows(const std::filesystem::path& rawPath,const std::filesystem::path& output,int w,int h){
    const uint64_t rawSize=uint64_t(w*3+1)*h, blocks=(rawSize+65534)/65535;
    const uint64_t idatLen=2+rawSize+blocks*5+4;
    if(idatLen>0x7fffffffu)throw std::runtime_error("PNG stream exceeds single-chunk limit");
    std::ifstream raw(rawPath,std::ios::binary);if(!raw)throw std::runtime_error("cannot reopen temporary PNG scanlines");
    std::ofstream out(output,std::ios::binary);if(!out)throw std::runtime_error("cannot write PNG: "+output.string());
    const unsigned char signature[8]={137,80,78,71,13,10,26,10};out.write(reinterpret_cast<const char*>(signature),8);
    unsigned char ihdr[13]={};ihdr[0]=static_cast<unsigned char>(w>>24);ihdr[1]=static_cast<unsigned char>(w>>16);ihdr[2]=static_cast<unsigned char>(w>>8);ihdr[3]=static_cast<unsigned char>(w);ihdr[4]=static_cast<unsigned char>(h>>24);ihdr[5]=static_cast<unsigned char>(h>>16);ihdr[6]=static_cast<unsigned char>(h>>8);ihdr[7]=static_cast<unsigned char>(h);ihdr[8]=8;ihdr[9]=2;pngChunk(out,"IHDR",ihdr,13);
    pngU32(out,uint32_t(idatLen));out.write("IDAT",4);uint32_t crc=0xffffffffu;for(char c:std::string("IDAT"))crc=pngCrcStep(crc,(unsigned char)c);
    auto put=[&](unsigned char c){out.put(char(c));crc=pngCrcStep(crc,c);};put(0x78);put(0x01);
    std::vector<unsigned char> buf(65535);uint64_t left=rawSize;uint32_t a=1,b=0;
    while(left){uint32_t n=uint32_t(std::min<uint64_t>(65535,left));raw.read(reinterpret_cast<char*>(buf.data()),n);if(uint32_t(raw.gcount())!=n)throw std::runtime_error("truncated temporary PNG scanlines");bool final=left==n;put(final?1:0);put(n&255);put(n>>8);uint16_t inv=uint16_t(~n);put(inv&255);put(inv>>8);for(uint32_t i=0;i<n;i++){unsigned char c=buf[i];put(c);a=(a+c)%65521;b=(b+a)%65521;}left-=n;}
    uint32_t ad=(b<<16)|a;put(ad>>24);put(ad>>16);put(ad>>8);put(ad);pngU32(out,crc^0xffffffffu);pngChunk(out,"IEND",nullptr,0);if(!out)throw std::runtime_error("failed writing PNG: "+output.string());
}
}
