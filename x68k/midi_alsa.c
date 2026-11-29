/*
 Support for Linux alsa MIDI output
 (not implemented yet!)
*/
#include "prop.h"
#include "winui.h"
#include "midi.h"

// for each machine.
// for alsa Sound
uint32_t
midiOutShortMsg(HMIDIOUT hmo, uint32_t dwMsg)
{
	(void)hmo;
	(void)dwMsg;
	return MMSYSERR_NOERROR;
}

uint32_t
midiOutLongMsg(HMIDIOUT hmo, LPMIDIHDR pmh, uint32_t cbmh)
{
	(void)hmo;
	(void)pmh;
	(void)cbmh;
	return MMSYSERR_NOERROR;
}

uint32_t
midiOutUnprepareHeader(HMIDIOUT hmo, LPMIDIHDR pmh, uint32_t cbmh)
{
	(void)hmo;
	(void)pmh;
	(void)cbmh;
	return MMSYSERR_NOERROR;
}

uint32_t
midiOutPrepareHeader(HMIDIOUT hmo, LPMIDIHDR pmh, uint32_t cbmh)
{
	(void)hmo;
	(void)pmh;
	(void)cbmh;
	return MMSYSERR_NOERROR;
}

uint32_t
mid_outDevList(LPHMIDIOUT phmo)
{
 return 0;
}

uint32_t
mid_inDevList(LPHMIDIOUT phmo)
{
 return 0;
}

uint32_t
midiOutClose(HMIDIOUT hmo)
{
	(void)hmo;
	return MMSYSERR_NOERROR;
}

uint32_t
midiOutReset(HMIDIOUT hmo)
{
	(void)hmo;
	return MMSYSERR_NOERROR;
}

void
midOutChg(uint32_t port_no, uint32_t bank)
{
	HMIDIOUT hmo;

	/* All note off */
	for (uint32_t msg=0x7bb0; msg<0x7bc0; msg++) {
		midiOutShortMsg(hmo, msg);
	}

	/* select BANK CC20 LSB */
	//uint32_t msg = ((bank << 16) | (0x20 << 8) | 0xb0);/*Bank select2*/
	//midiOutShortMsg(hmo, msg);

 return;
}

void
midInChg(uint32_t port_no)
{
 return;
}


//  --- I/O Read ---
// for  CZ-6BM1 I/F and exp. slot
uint8_t MIDI_Read(uint32_t adr)
{
	uint8_t ret = 0x00;

	switch(adr)
	{
	case 0xeafa00 ... 0xeafa0f: /*CZ-6BM1(this 1st MIDI)*/
	  if(Config.MIDI_SW){break;}
	case 0xeafa10 ... 0xeafaff: /*CZ-6BM1(2nd MIDI)*/
	case 0xeafb00 ... 0xeafbff: /*CZ-6BN1(parallel)*/
	case 0xeafc00 ... 0xeafdff: /*CZ-6BF1(RS232C 5ch)*/
	case 0xeafe00 ... 0xeaffff: /*CZ-6BG1(GPIB)*/
	default://rm_buserr
	 	BusErrFlag = 1;
		BusErrAdr = adr;
		return 0x00;
	}

	switch(adr & 0x0f) /*CZ-6BM1(1st MIDI)*/
	{
	case 0x01://R00
		ret = (MIDI_Vector | MIDI_IntVect);
		MIDI_IntVect=0x10;
		break;
	case 0x03://R01
		break;
	case 0x05://R02
		ret = MIDI_IntFlag;
		break;
	case 0x07://R03
		break;
	case 0x09:			// R04, 14, ... 94
		switch(MIDI_RegHigh)
		{
		case 0:
			break;
		case 1:
			break;
		case 2:
			break;
		case 3:// R34 FIFO-Rx Status [Rdy OV FE PE BRK OL AHB Bsy]
			if(RxW_point > RxR_point){
			  ret = 0x80;// FIFOにデータあり(NoError)
			}
			break;
		case 4:
			break;
		case 5:// R54 FIFO-Tx Status [emp Rdy - -  - Idl - Bsy]
			if (MIDI_Buffered==0){
				  ret = 0xc0;// FIFO empty & Tx ready & Idl
			}
			else{
				if (MIDI_Buffered<MIDIFIFOSIZE){
				  ret = 0x41;// FIFO に空きがある 送信中
				}
				else{
				  ret = 0x01;// FIFO に空きがない 送信中
				}
			}
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			break;
		case 9:
			break;
		}
		break;
	case 0x0b:			// R05, 15, ... 95
		switch(MIDI_RegHigh)
		{
		case 0:
			break;
		case 1:
			break;
		case 2:
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			break;
		case 9:
			break;
		}
		break;
	case 0x0d:			// R06, 16, ... 96
		switch(MIDI_RegHigh)
		{
		case 0:
			break;
		case 1://  R16 Rx Read from FIFO
			if(RxW_point > RxR_point){
			  ret = Rx_buff[RxR_point];
			  RxR_point++;
			}
			if(RxR_point == RxW_point){
			  RxW_point = 0;
			  RxR_point = 0;
			}
			break;
		case 2:
			break;
		case 3://  R36
			if(RxW_point > RxR_point){
			  ret = Rx_buff[RxR_point];
			  RxR_point++;
			}
			if(RxR_point == RxW_point){
			  RxW_point = 0;
			  RxR_point = 0;
			}
			break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			break;
		case 9:
			break;
		}
		break;
	case 0x0f:			// R07, 17, ... 97
		switch(MIDI_RegHigh)
		{
		case 0:
			break;
		case 1:// R17
			break;
		case 2:
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			break;
		case 9:
			break;
		}
		break;
	default:
		break;
	}
	return ret;
}


static void AddDelayBuf(uint8_t msg)
{
	int32_t newptr = (DBufPtrW+1)%MIDIDELAYBUF;

	if ( newptr!=DBufPtrR ) {
		DelayBuf[DBufPtrW].time = Get_msecCount();
		DelayBuf[DBufPtrW].msg  = msg;
		DBufPtrW = newptr;
	}
}


void MIDI_DelayOut(uint32_t delay)
{
	uint64_t t = Get_msecCount();

	while ( DBufPtrW!=DBufPtrR ) {
		if ( (t-DelayBuf[DBufPtrR].time)>=delay ) {
			midi_data_out(DelayBuf[DBufPtrR].msg);
			DBufPtrR = (DBufPtrR+1)%MIDIDELAYBUF;
		} else
			break;
	}
}


//  --- I/O Write ---
// for  CZ-6BM1 I/F and exp. slot
void MIDI_Write(uint32_t adr, uint8_t data)
{
	switch(adr)
	{
	case 0xeafa00 ... 0xeafa0f: /*CZ-6BM1(this 1st MIDI)*/
	  if(Config.MIDI_SW){break;}
	case 0xeafa10 ... 0xeafaff: /*CZ-6BM1(2nd MIDI)*/
	case 0xeafb00 ... 0xeafbff: /*CZ-6BN1(parallel)*/
	case 0xeafc00 ... 0xeafdff: /*CZ-6BF1(RS232C 5ch)*/
	case 0xeafe00 ... 0xeaffff: /*CZ-6BG1(GPIB)*/
	default://wm_buserr
	 	BusErrFlag = 2;
		BusErrAdr = adr;
		return;
	}


	switch(adr & 0x0f)
	{
	case 0x01://R00
		break;
	case 0x03://R01
		MIDI_RegHigh = data&0x0f;
		if (data&0x80) MIDI_Init();
		break;
	case 0x05://R02
		break;
	case 0x07://R03 割り込みクリア
		MIDI_IntFlag &= (data ^ 0xff);
		break;
	case 0x09:			// R04, 14, ... 94
		switch(MIDI_RegHigh)
		{
		case 0:
			MIDI_Vector = (data&0xe0);
			break;
		case 1://R14
			break;
		case 2:
			break;
		case 3:
			break;
		case 4://R44
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			MIDI_GTimerMax = (MIDI_GTimerMax&0xff00)|(uint32_t)data;
			break;
		case 9:
			break;
		}
		break;
	case 0x0b:			// R05, 15, ... 95
		switch(MIDI_RegHigh)
		{
		case 0:
			MIDI_R05 = data & 0x0f;
			break;
		case 1://R15
			break;
		case 2://R25
			break;
		case 3:// R35 clear
			if((data & 0x80) != 0){
			  RxW_point = 0;
			  RxR_point = 0;
			}
			MIDI_R35 = data;
			break;
		case 4:
			break;
		case 5://R55 Tx FIFO制御
			MIDI_R55 = data;
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			MIDI_GTimerMax = (MIDI_GTimerMax&0xff)|(((uint32_t)(data&0x3f))*256);
			if (data&0x80)
				MIDI_GTimerVal = MIDI_GTimerMax*80;
			break;
		case 9:
			break;
		}
		break;
	case 0x0d:			// R06, 16, ... 96
		switch(MIDI_RegHigh)
		{
		case 0://R06 割り込みイネーブル
			MIDI_IntEnable = data;
			break;
		case 1:
			break;
		case 2:
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:			// Out Data Byte
			if (!MIDI_Buffered)
				MIDI_BufTimer = MIDIBUFTIMER;
			MIDI_Buffered ++;
			AddDelayBuf(data);
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			MIDI_MTimerMax = (MIDI_MTimerMax&0xff00)|(uint32_t)data;
			break;
		case 9:
			break;
		}
		break;
	case 0x0f:			// R07, 17, ... 97
		switch(MIDI_RegHigh)
		{
		case 0:
			break;
		case 1://R17
			if((data & 0x01) != 0){
			  if(RxW_point > RxR_point){ RxR_point++; }
			}
			break;
		case 2:
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			MIDI_MTimerMax = (MIDI_MTimerMax&0xff)|(((uint32_t)(data&0x3f))*256);
			if (data&0x80)
				MIDI_MTimerVal = MIDI_MTimerMax*80;
			break;
		case 9:
			break;
		}
		break;
	default:
		break;
	}

 return;
}

