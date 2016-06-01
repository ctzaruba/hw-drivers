#include "nrf905_mbed.h"
#include "mbed.h"

// konstruktor
NRF905::NRF905(PinName mosi, PinName miso, PinName sck, PinName csn, PinName ce, PinName pwr, PinName txe, PinName am, PinName dr)
            :nrf_spi(mosi, miso, sck), nrf_csn(csn), nrf_ce(ce), nrf_pwr(pwr), nrf_txe(txe), nrf_am(am), nrf_dr(dr)
{
    // startovní konfigurace pinů
    nrf_csn = 1;
    nrf_pwr = 1;// nRF905 power on
    nrf_ce  = 0;// Set nRF905 in standby mode
    nrf_txe = 0;// set radio in Rx mode
    
    // todo: pohlídat si format, jestli je druhý parametr správně
    nrf_spi.format(8,0);

    wait_ms(3);
    // vždy po inicializaci se musí zapsat aspoň nějaká konfigurace,
    // protože po ztrátě napájení se konfigurace z čipu SMAŽE
    write_default_configuration();
    wait_ms(3);
    
    set_rx();
    
    // todo: tady byla ještě funkce rx_packet, aby procesor z čipu natvrdo vyčetl po startu data, pokud tam nějaké byly
    // todo: asi to tu není potřeba, ale kdo ví

}  

void NRF905::read_config(unsigned char *conf_buf)
{
  NRF905_Cmd_TypeDef cmd	=	NRF905_RC;

  nrf_csn=0;
  nrf_spi.write(cmd);
  
  for (int i=0; i<10; i++)
  {
    conf_buf[i] = nrf_spi.write(0x00);
  }
  
  nrf_csn=1;
}      
 
void NRF905::write_config(unsigned char *conf_buf)
{
  NRF905_Cmd_TypeDef cmd = NRF905_WC;

  nrf_csn=0;
  nrf_spi.write(cmd);
  
  for (int i=0; i<10; i++)
  {
    nrf_spi.write(conf_buf[i]);
  }
  
  nrf_csn=1;
} 

void NRF905::write_default_config(void)
{

	uint8_t default_config[10] = {
		0x6C,					// channel
		0x0C,					// paPwr +10 dBm
		0x44,					// TxAfw+RxAfw = 4
		0x20, 0x20,				// TxPw + RxPw = 32
		0xE7, 0xE7, 0xE7, 0xE7,	// address
		0x58					// 8bit CRC, CRC EN, 16MHz XTAL, no external signal, output freq 500 kHz
	};

  NRF905_Cmd_TypeDef cmd = NRF905_WC;

  nrf_csn=0;
  nrf_spi.write(cmd);
  
  for (int i=0; i<10; i++)
  {
    nrf_spi.write(default_config[i]);
  }
  
  nrf_csn=1;
} 

void NRF905::set_tx(void)
{
  if(NRF905_status!=NRF905_TX)
  {
    NRF905_status = NRF905_TX;
    nrf_txe=1;
    nrf_ce=0;
    // delay for mode change(>=650us)
    wait_us(650);
  }
}


void NRF905::set_rx(void)
{
	if(NRF905_status!=NRF905_RX)
  {
    NRF905_status = NRF905_RX;
    nrf_txe=0;
    nrf_ce=1;
    // delay for mode change(>=650us)
    wait_us(650);
  }
}

void NRF905::tx_packet(unsigned char *buff, uint32_t len)
{

  // defaultní adresa, kam se vysílá, není-li uvedeno v parametru přetěžované funkce jinak
  uint8_t tx_address[4] = {0xE7, 0xE7, 0xE7, 0xE7};

  NRF905_Cmd_TypeDef cmd;
  int i;
  
  // pošle čipu příkaz o tom, že se bude odesílat packet
  cmd	=	NRF905_WTP;
  nrf_csn=0;
  nrf_spi.write(cmd);

  // čip žere 32B platných dat, takže pokud jich posílám míň, je třeba je doplnit nulama
  for (i = 0; i < 32; i++){
    if(i<len) 
    {
      nrf_spi.write(buff[i]);
    }
    else
    {
      nrf_spi.write(0);
    }
  }
  
  nrf_csn=1;  
  
  // tu musí být nějaký wait, aby SS stihl skočit do HIGH a zase do LOW
  wait_ms(1);
  
  // zapíše do čipu adresu, kam se bude packet posílat
  cmd=NRF905_WTA;
  nrf_csn=0;  
  nrf_spi.write(cmd);
  
  for (i = 0; i < 4; i++){
    nrf_spi.write(tx_address[i]);
  }
  
  nrf_csn = 1;
          
  // Set TRX_CE high, start Tx data transmission, CE pulse        
  nrf_txe = 1;
  nrf_ce = 1;  
  wait_us(10);
  nrf_ce = 0;      
            
}

// todo: dodělat přetíženou funkci s třetím parametrem s adresou

void NRF905::rx_packet(unsigned char *buff, uint32_t len){
  NRF905_Cmd_TypeDef cmd;
  int i;
    
  nrf_ce = 0; 
  nrf_csn = 0;
  
  // zapíše do čipu příkaz, že se bude vyčítat packet
  cmd=NRF905_RRP;
  nrf_spi.write(cmd);
  
  // vyclockava data ven, dokud pin DataReady nespadne do nuly, maximalne vsak 32 znaku
  for(i=0; i<32; i++){
    buff[i] = nrf_spi.write(0x00);
    msglen++;
    if(nrf_dr == 0){
      break;
    }
  }
    
    *len = msglen;
    
    nrf_csn = 1;
    nrf_ce = 1;    
    
} 


void config_GetChNo(uint16_t *chno)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte celou konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(tmpconf);

  tmp |= tmpconf[0] + ((tmpconf[1] & 0x01) << 8);	// 8b + 1b z chan num

  *chno = tmp;
}

void config_SetChNo(uint16_t chno)
{
  uint8_t tmpconf[10];

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(tmpconf);

	tmpconf[0] = chno & 0xFF;		// Pouze spodnich 8b
	tmpconf[1] &= 0xFE;			// 9. bit vynuluju
	tmpconf[1] |= (chno >> 8) & 0x01; // 9. bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(tmpconf);
}

void config_GetFreqBand(uint8_t *band)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z cipu
	NRF905_ReadConfiguration(tmpconf);

  tmp = tmpconf[1] & (0b10 >> 1);

  *band = tmp;
}

void config_SetFreqBand(uint8_t band)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z cipu
	NRF905_ReadConfiguration(tmpconf);

	band &= (0b10 >> 1);					// Vezmu jen informaci 0/1
	tmpconf[1] &= (~0b10);		// b1 v registru vynuluju
	tmpconf[1] |= (band << 1); 	// b1 bit nastavim podle parametru

  // zapise konfiguraci fyzicky do chipu
  NRF905_WriteConfiguration(tmpconf);
}

void config_GetAutoRetran(uint8_t *autoRetran)
{
	uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	tmp = tmpconf[1] & 0x20;
  tmp >>= 5;
  *autoRetran = tmp;
}

void config_SetAutoRetran(uint8_t autoRetran)
{
  uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	autoRetran &= (0x20 >> 5);					// Vezmu jen informaci 0/1
	tmpconf[1] &= (~0x20);			// b5 v registru vynuluju
	tmpconf[1] |= (autoRetran << 5); 	// b5 bit nastavim podle parametru


	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetRxRedPwr(uint8_t *rxRedPwr)
{
	uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = tmpconf[1] & 0x10;
  tmp >>= 4;

	*rxRedPwr = tmp;
}

void config_SetRxRedPwr(uint8_t rxRedPwr)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	rxRedPwr &= (0x10 >> 4);				// Vezmu jen informaci 0/1
	tmpconf[1] &= (~0x10);		// b5 v registru vynuluju
	tmpconf[1] |= (rxRedPwr << 4);// b5 bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetPaPwr(uint8_t *paPwr)
{
uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = tmpconf[1] & 0x0C;
  tmp >>= 2;

  *paPwr = tmp;
}

void config_SetPaPwr(uint8_t paPwr)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	paPwr &= (0x0C >> 2);					// Vezmu jen informaci 0/1
	tmpconf[1] &= (~0x0C);		// b2 a b3 v registru vynuluju
	tmpconf[1] |= (paPwr << 2); 	// b2 a b3 nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetHfreqPll(uint8_t *hfreqPll)
{
  uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	// vytahne prislusny bit a zarovna ho vpravo
  tmp = tmpconf[1] & 0x02;
  tmp >>= 1;

	*hfreqPll = tmp;
}

void config_SetHfreqPll(uint8_t hfreqPll)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	hfreqPll &= (0x02 >> 1);					// Vezmu jen informaci 0/1
	tmpconf[1] &= (~0x02);			// b1 v registru vynuluju
	tmpconf[1] |= (hfreqPll << 1); 	// b1 bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetTxAfw(uint8_t *txAfw)
{
	uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	// vytahne prislusne bity a zarovna je vpravo
  tmp = (tmpconf[2] & 0x70);
  tmp >>= 4;

  *txAfw = tmp;
}

void config_SetTxAfw(uint8_t txAfw)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	txAfw &= (0x70 >> 4);					// Vezmu jen informaci na spodnich trech bitech
	tmpconf[2] &= (~0x70);		// b6:b4 v registru vynuluju
	tmpconf[2] |= (txAfw << 4); 	// b6:b4  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetRxAfw(uint8_t *rxAfw)
{
  uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = (tmpconf[2] & 0x07);

  *rxAfw = tmp;
}

void config_SetRxAfw(uint8_t rxAfw)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	rxAfw &= (0x07 >> 0);					// Vezmu jen informaci na spodnich trech bitech
	tmpconf[2] &= (~0x07);		// b2:b0 v registru vynuluju
	tmpconf[2] |= (rxAfw << 0); 	// b2:b0  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetRxPw(uint8_t *rxPw)
{
	uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = (tmpconf[3] & 0x3F);

	*rxPw = tmp;
}

void config_SetRxPw(uint8_t rxPw)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	rxPw &= (0x3F >> 0);					// Vezmu jen informaci na spodnich trech bitech
	tmpconf[3] &= (~0x3F);		// b5:b0 v registru vynuluju
	tmpconf[3] |= (rxPw << 0); 	// b5:b0  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetTxPw(uint8_t *txPw)
{
	uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = (tmpconf[4] & 0x3F);

  *txPw = tmp;
}

void config_SetTxPw(uint8_t txPw)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	txPw &= (0x3F >> 0);					// Vezmu jen informaci na spodnich trech bitech
	tmpconf[4] &= (~0x3F);		// b5:b0 v registru vynuluju
	tmpconf[4] |= (txPw << 0); 	// b5:b0  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetRxAddress(uint32_t *rxAddress)
{
	uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = tmpconf[8];
  tmp <<= 8 ;
  tmp |= tmpconf[7];
  tmp <<= 8 ;
  tmp |= tmpconf[6];
  tmp <<= 8 ;
  tmp |= tmpconf[5];

  *rxAddress = tmp;
}

void config_SetRxAddress(uint32_t rxAddress)
{
  uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// uloží si do pomocné proměnné adresu pro příjem, aby se s ní dalo pracovat jinde
	address = rxAddress;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	tmp = (uint8_t) (rxAddress>>24);
  tmpconf[8] = tmp&0xFF;

	tmp = (uint8_t) (rxAddress>>16);
  tmpconf[7] = tmp&0xFF;

	tmp = (uint8_t) (rxAddress>>8);
  tmpconf[6] = tmp&0xFF;

  tmpconf[5] = (uint8_t)(tmp&0xFF);

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetCrcMode(uint8_t *crcMode)
{
	uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = tmpconf[9] & 0x80;
  tmp >>= 7;

  *crcMode = tmp;
}

void config_SetCrcMode(uint8_t crcMode)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	crcMode &= (0x80 >> 7);					// Vezmu jen informaci na spodnich trech bitech
	tmpconf[9] &= (~0x80);		// b7 v registru vynuluju
	tmpconf[9] |= (crcMode << 7); // b7  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetCrcEn(uint8_t *crcEn)
{
  uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = tmpconf[9] & 0x40;
  tmp >>= 6;

  *crcEn = tmp;
}

void config_SetCrcEn(uint8_t crcEn)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	crcEn &= (0x40 >> 6);					// Vezmu jen informaci na spodnich trech bitech
	tmpconf[9] &= (~0x40);		// b6 v registru vynuluju
	tmpconf[9] |= (crcEn << 6); 	// b6  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetXof(uint8_t *xof)
{
	uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = tmpconf[9] & 0x38;
  tmp >>= 3;

  *xof = tmp;
}

void config_SetXof(uint8_t xof)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	xof &= (0x38 >> 3);					// Vezmu jen informaci na spodnich trech bitech
	tmpconf[9] &= (~0x38);		// b5:b3 v registru vynuluju
	tmpconf[9] |= (xof << 3); 	// b5:b3  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetUpClkEn(uint8_t *upClkEn)
{
  uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = tmpconf[9] & 0x04;
  tmp >>= 2;

  *upClkEn = tmp;
}

void config_SetUpClkEn(uint8_t upClkEn)
{
  uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	upClkEn &= (0x4 >> 2);					// Vezmu jen informaci na spodnich trech bitech
	tmpconf[9] &= (~0x04);		// b2 registru vynuluju
	tmpconf[9] |= (upClkEn << 2); // b2 bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}

void config_GetUpClkFreq(uint8_t *upClkFreq)
{
	uint8_t tmpconf[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

  tmp = tmpconf[9] & 0x03;

  *upClkFreq = tmp;
}

void config_SetUpClkFreq(uint8_t upClkFreq)
{
	uint8_t tmpconf[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	read_config(tmpconf);

	upClkFreq &= (0x3 >> 0);					// Vezmu jen informaci na spodnich trech bitech
	tmpconf[9] &= (~0x03);			// b1:b0 v registru vynuluju
	tmpconf[9] |= (upClkFreq << 0); 	// b1:b0  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	write_config(tmpconf);
}
   