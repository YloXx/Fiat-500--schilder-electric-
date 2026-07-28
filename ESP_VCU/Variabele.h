  long prev = 0;
  long CycleMax = 0;

  bool ContactAan;
  bool StartPuls;
  bool DeurContact;
  bool RemContact;
  bool Inverter_Enable;
  bool Dash_licht_Button;
  bool Cruise;
  bool Waterpomp;
  bool Vacuumpomp;
  bool Oliepomp;

  bool ForwardRequest;
  bool ReverseRequest;
  bool Reverse;

  int VCU_StartState;

  byte ACcur=0;
  byte CABlim=0;
  byte Pilot=0;
  bool PP=false;

  byte CAN781RX[8];
  

  float ADC_Value1;
  float ADC_Value2;
  float ADC_Value3;
  float ADC_Value4;
  float ADC_ValueVCU_Voltage;
  float FiltertVCU_Voltage;

  bool VCU_Aan;
  int VCU_State = 0;
  bool InverterDirection;   //false voor vooruit


  //contact timer
  unsigned long startMillis;  //some global variables available anywhere in the program
  unsigned long ReverseMillis;
  unsigned long ChargeMillis;
  unsigned long currentMillis;
  const unsigned long StartPeriod = 15000;  //the value is a number of milliseconds
  const unsigned long UitstapPeriod = 5000;  //the value is a number of milliseconds

  uint16_t TorqueVal=10000;
  uint16_t TorqueReq=0;
  byte  TorqueLo=0;
  byte  TorqueHi=0;
  byte  function=0x00; 

  float TPS;
  float TPS1;
  float TPS2;
  float Clutch;
  int TPS_Diff;
  int TPS_DiffMin;
  int TPS_DiffMax;
  int ADC1_Min = 0;
  int ADC2_Min = 0;
  int ADC4_Min = 120;
  int ADC1_Max = 2000;
  int ADC2_Max = 2000;
  int ADC4_Max = 180;
  int TorqueCommandMin = 0;
  float TorqueCommandMax = 850;   //850 = 75Nm
  float MaxPower = 350000;       //maximaal motor vermogen in watt
  float MaxSpeedLimiterStart = 7500;  //toerental start limmiter
  float MaxSpeedLimiterEnd = 8500;  //toerental eind limmiter
  float MaxSpeedLimiter;              //factor tussen 0 en 1
  float MaxTorqueByRPM;
  float MaxTorqueCalculated;
  float Max_Regen = 200;        //200 = 20Nm
  float RegenLimiter;           //0 tot 1
  float RegenDerateRPM = 500;
  float Target_TorqueCommand;
  long TPS_RegenPoint = 15; //punt van regen in %


  float PP_Voltage;
  float PP_Ref = 4600;
  float PP_PullUp = 1000;
  float PP_Res = 0;
  bool ChargePlugDetected;
  bool ChargePlugWasDisconnected;



  ////////sleep parameters//////////////
  #define uS_TO_S_FACTOR 1000000ULL  /* Conversion factor for micro seconds to seconds */
  #define TIME_TO_SLEEP  5        /* Time ESP32 will go to sleep (in seconds) */
  //#define BUTTON_PIN_BITMASK 0xC000 // pin 14 en 15
  #define BUTTON_PIN_BITMASK 0x8000 // pin 15
  RTC_DATA_ATTR int bootCount = 0;






  //motor status
  int motorRPM = 0;
  int motorTempPeak = 0;
  int motorTemp1 = 0;
  int motorTemp2 = 0;
  int motorHVbatteryVolts = 0;
  int motorTorque = 0;
  int motorCurrent1 = 0;
  int motorCurrent2 = 0;
  int avgMotorTemp = 0;
  int motorPower = 0;
  bool InverterInDrive = 0;

  int inverterTemp1 = 0;
  int inverterTemp2 = 0;
  int avgInverterTemp = 0;

  //BMS
  float BMS_Power;
  int BMS_SOC;
  int BMS_Voltage;
  signed int BMS_Current;
  int BMS_MinCellVoltage;
  int BMS_MaxCellVoltage;
  int BMS_MinTemperature;
  int BMS_MaxTemperature;
  int BMS_ConnectedModules;
  int BMS_Status;
  #define BMS_Boot 0
  #define BMS_Ready 1
  #define BMS_Drive 2
  #define BMS_Charge 3
  #define BMS_Precharge 4
  #define BMS_Error 5
  String BMS_StatusTXT;

  //DC-DC converter
  uint16_t setVolts = 398, actVolts , termAmps;
  int16_t actAmps;
  uint8_t currentRamp;
  bool clearToStart=true;
  static uint8_t chgStatus , evseDuty;
  static float dcBusV , temp_1 , temp_2 , temp_3 , temp_4 , temp_5 , ACVolts , DCAmps , ACAmps;
  static float LV_Volts , LV_Amps;
  static float Voltspnt = 398400;


  // //tesla charger
  // int MaxDCvoltage;
  // int MaxDCcurrent;
  // int DCvoltage;
  // int DCcurrent;
  // int Charging;
  // bool ChargePlugDetected;
  // int SetDCvoltage = 398;
  // int SetDCcurrent = 30;
  // int SetDCcurrentMax = 30;
  // byte SetACcurrent;
  // int SetCharging;
  // signed int ChargerTemp;
  int MaxCellVoltageCharge = 4180;
  int MacSOCCharge = 10000;
  signed long MinChargeCurrent = 30;  //3 amp
  int ACChargeState;
  bool ChargeFinished;


  //current sensor
  signed long Miliamps;     //mA
  signed long Voltage1;     //mV
  signed long Voltage2;
  signed long Voltage3;
  int SOC;
  signed long MiliampsLast;  //mA
  signed long Voltage1Last;  //mV   
  signed long MiliampsDelta;  //mA
  signed long MiliampsThreshold = -50000;  //mA
  signed long Voltage1Delta;   //mV
  float BatteryResistanceValue = 0.07; //ohm
  signed long Voltage1Corrected;  //mV  
  float SOCCorrectedFilt;
  int SOCCorrected;
  bool BMSOnline;
  bool CurrentSensorOnline;

  class CANTimer {       
    public:       
      unsigned long ReceivedMillis;      
      unsigned long previousMillis;
      unsigned long Interval;
      unsigned long Timeout;
      bool Online;
      float Frequentie;
  };
  class TaskTimer {       
    public:       
      unsigned long StartMillis;      
      unsigned long StopMillis;
      unsigned long MaxMillis;
      unsigned long MinMillis = 100000000;
      unsigned long Duration;
  };

  CANTimer CANTimer_321;
  CANTimer CANTimer_322;
  CANTimer CANTimer_323;
  CANTimer CANTimer_324;
  CANTimer CANTimer_351;
  CANTimer CANTimer_355;
  CANTimer CANTimer_356;
  CANTimer CANTimer_35A;
  CANTimer CANTimer_373;
  CANTimer CANTimer_372;
  CANTimer CANTimer_278;
  CANTimer CANTimer_28B;
  CANTimer CANTimer_298;
  CANTimer CANTimer_734;
  CANTimer CANTimer_735;
  CANTimer CANTimer_108;
  CANTimer CANTimer_109;
  CANTimer CANTimer_110;
  CANTimer CANTimer_521;
  CANTimer CANTimer_522;
  CANTimer CANTimer_523;
  CANTimer CANTimer_524;
  CANTimer CANTimer_780;
  CANTimer CANTimer_781;
  CANTimer CANTimer_790;
  CANTimer CANTimer_3B4;

  TaskTimer TimerMsgs100ms;
  TaskTimer Timercheckforinput;
  TaskTimer TimerInputs;
  TaskTimer TimerADC_Read;
  TaskTimer TimerDebug;
  TaskTimer TimerAC_Charger;
  TaskTimer TimerNextionUpdate;
  TaskTimer TimerNextionListen;   



