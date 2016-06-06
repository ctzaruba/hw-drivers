#ifndef NRF905_mbed_h
#define NRF905_mbed_h

#include "mbed.h"

typedef enum
{
	NRF905_SLEEP	= 0x00,
	NRF905_TX		= 0x01,
	NRF905_RX		= 0x02
} NRF905_StatusTypeDef;

typedef enum
{
	NRF905_WC		= 0x00,
	NRF905_RC		= 0x10,
	NRF905_WTP		= 0x20,
	NRF905_RTP		= 0x21,
	NRF905_WTA		= 0x22,
	NRF905_RTA		= 0x23,
	NRF905_RRP		= 0x24
} NRF905_Cmd_TypeDef;

class NRF905
{
public:

  // konstruktor
  NRF905(PinName mosi, PinName miso, PinName sck, PinName csn, PinName ce, PinName pwr, PinName txe, PinName am, PinName dr);
    
  // všeobecná konfigurace čipu
  void read_config(uint8_t *conf_buf);
  void write_config(uint8_t *conf_buf);
  void write_default_config(void);
  
  // přepnutí do režimu TX nebo RX
  // todo: zvážit, jestli nebude čip defaultně vždycky v Rx a tohle nebudou privátní funkce
  void set_tx(void);
  void set_rx(void);
  
  // zapne/vypne/resetuje čip
  void start();
  void stop();
  void reset(uint8_t delay);  

  // odeslání/přečtení packetu
  //uint8_t tx_packet(uint8_t *buff, uint32_t len);
  // přetížená funkce, kdy je možné volitelně předat parametr, na jakou adresu se mají data poslat
  uint8_t tx_packet(uint8_t *buff, uint32_t len, uint32_t addr = 0xE7E7E7E7);
  uint8_t rx_packet(uint8_t *buff, uint32_t *len);
    
  // vytažení některých parametrů
  void config_GetChNo(uint16_t *chno);
  void config_SetChNo(uint16_t chno);

  void config_GetAutoRetran(uint8_t *autoRetran);
  void config_SetAutoRetran(uint8_t autoRetran);

  void config_GetRxRedPwr(uint8_t *rxRedPwr);
  void config_SetRxRedPwr(uint8_t rxRedPwr);

  void config_GetPaPwr(uint8_t *paPwr);
  void config_SetPaPwr(uint8_t paPwr);

  void config_GetHfreqPll(uint8_t *hfreqPll);
  void config_SetHfreqPll(uint8_t hfreqPll);

  void config_GetTxAfw(uint8_t *txAfw);
  void config_SetTxAfw(uint8_t txAfw);

  void config_GetRxAfw(uint8_t *rxAfw);
  void config_SetRxAfw(uint8_t rxAfw);

  void config_GetRxPw(uint8_t *rxPw);
  void config_SetRxPw(uint8_t rxPw);

  void config_GetTxPw(uint8_t *txPw);
  void config_SetTxPw(uint8_t txPw);

  void config_GetRxAddress(uint32_t *rxAddress);
  void config_SetRxAddress(uint32_t rxAddress);

  void config_GetCrcMode(uint8_t *crcMode);
  void config_SetCrcMode(uint8_t crcMode);

  void config_GetCrcEn(uint8_t *crcEn);
  void config_SetCrcEn(uint8_t crcEn);

  void config_GetXof(uint8_t *xof);
  void config_SetXof(uint8_t xof);

  void config_GetUpClkEn(uint8_t *upClkEn);
  void config_SetUpClkEn(uint8_t upClkEn);

  void config_GetUpClkFreq(uint8_t *upClkFreq);
  void config_SetUpClkFreq(uint8_t upClkFreq); 

private:  

    SPI nrf_spi;
    DigitalOut nrf_csn;
    DigitalOut nrf_ce;
    DigitalOut nrf_pwr;
    DigitalOut nrf_txe;
    DigitalIn nrf_am;
    DigitalIn nrf_dr;
    
    uint32_t address = 0x00000000;

    NRF905_StatusTypeDef  NRF905_status = NRF905_SLEEP;
    

};

extern NRF905 nrf905;

#endif

