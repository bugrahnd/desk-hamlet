static bool unpack(int id,u32*to,int h){char n[16];if(id==1)strcpy(n,"atlas.xz");else snprintf(n,16,"reg%d.xz",id-10);return mac_lzma(mac_res(n),to,ATLAS_W*(size_t)h*4);}
