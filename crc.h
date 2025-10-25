#ifndef CRC_H
#define CRC_H

int compute_crc(unsigned short* dat,int blen);

unsigned char get_crc(unsigned char *data, unsigned char count);//for 1 wire

#ifndef BIG_ENDIAN
#define BIG_ENDIAN
#endif


#define QUOTIENT 0x04c11db7

class Crc32{
 public:
  unsigned int crc32_table[256];
  int bat[256];
 private:
  unsigned int crc;//this must be 32 bits
  unsigned int Reflect(unsigned int ref, char ch){
    unsigned int value=0;
    for(int i = 0; i < ch ; i++){
      if(ref & 1)
        value |= 1 << (ch-i-1);
      ref >>= 1;
    }
    return value;
  }

  void init_crc32_table(){
    unsigned int crc1;
    unsigned int t1,t2;
    for(int i = 0; i < 256; i++){  
#ifdef BIG_ENDIAN
      crc1 = i << 24;
#else
      crc1=Reflect(i, 8)<<24;
#endif
      for (int j = 0; j < 8; j++){
        if(crc1&0x80000000)
          t1=QUOTIENT;
        else
          t1=0;
        
        t2=(crc1<< 1);
        crc1 =t1^t2 ;
      }
#ifdef BIG_ENDIAN
      crc32_table[i] = crc1;
      bat[crc1 & 0377] = i;
#else 
      crc32_table[i] = Reflect(crc1, 32);
#endif
    }
  }
 public:
  Crc32(){
    init_crc32_table();
  }
  void Reset(){
    crc=0;
  }
  void Add(unsigned char c){
          int j= (crc >> 24 ) ^ c;
          crc = ( crc << 8 ) ^ crc32_table[j];  
  }
  void SetValidCrc(unsigned int valid_crc) {
	crc = valid_crc;
  }
  void Reverse(unsigned char c) {
	int j = bat[crc & 0377];
        crc = ((j ^ c) << 24) | ((crc ^ crc32_table[j]) >> 8);
  }
  unsigned int Get(){
    return crc;
  }
};

unsigned char command_crc(unsigned char* v,int num);



#endif
