#include <esp32_can.h>
#include <Metro.h>
#include "config.h"
#include "Variabele.h"

Metro timer_Debug = Metro(1000);

CAN_FRAME rx_frame;
CAN_FRAME tx_frame;


Metro timer_Frames100 = Metro(40);
Metro timer_Outputs = Metro(1000);
Metro timer_ADC = Metro(10);
Metro timer_Input = Metro(10);
Metro timer_Nextion = Metro(300);
Metro timer_NextionGraph = Metro(100);
Metro timer_AC_Charger = Metro(100);
Metro timer_VCU_Status = Metro(100);
Metro timer_LIM10 = Metro(10);
Metro timer_LIM100 = Metro(100);
Metro timer_LIM200 = Metro(200);
Metro timer_LIM600 = Metro(600);
Metro timer_LIM1000 = Metro(1000);
Metro timer_ACChargerLoop = Metro(1000);
Metro timer_BatteryResistance = Metro(1000);
byte i=0;
//nextion
#include "EasyNextionLibrary.h" // Include EasyNextionLibrary
EasyNex myNex(Serial2);   // Create an object of EasyNex class with the name < myNex >
uint16_t voltageGraph;   // a variable to store the reading


void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(500000);
  Serial.println("Initializing ...");


  Serial.println("Device type VCU");
  pinMode(IN1, INPUT);
  pinMode(IN2, INPUT);
  pinMode(IN3, INPUT);
  pinMode(IN4, INPUT);
  pinMode(IN5, INPUT);
  pinMode(IN6, INPUT);
  pinMode(IN1, INPUT_PULLDOWN);
  pinMode(IN2, INPUT_PULLDOWN);
  pinMode(IN3, INPUT_PULLDOWN);
  pinMode(IN4, INPUT_PULLDOWN);
  pinMode(IN5, INPUT_PULLDOWN);
  pinMode(IN6, INPUT_PULLDOWN);
  pinMode(OUT1, OUTPUT); 
  // pinMode(StatusLED, OUTPUT);
  myNex.begin(250000); // Begin the object with a baud rate of 115200
  Serial2.begin(250000, SERIAL_8N1, RXD2, TXD2);
  CAN0.setCANPins(GPIO_NUM_16, GPIO_NUM_17);  //RX, TX
  CAN0.begin(500000);
  Serial.println("Ready ...!");
  LEDPettern = LED_OK;  

  #ifdef deepsleep
  //speep
  //Print the wakeup reason for ESP32
  print_wakeup_reason();
  //deur open wakker worden
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_14,0); //1 = High, 0 = Low
  //contact aan wakker worden
  esp_sleep_enable_ext1_wakeup(BUTTON_PIN_BITMASK,ESP_EXT1_WAKEUP_ANY_HIGH);
  #endif



  CAN0.watchFor(0x351); //setup a special filter
  CAN0.watchFor(0x355); //setup a special filter
  CAN0.watchFor(0x356); //setup a special filter
  CAN0.watchFor(0x35A); //setup a special filter
  CAN0.watchFor(0x373); //setup a special filter
  CAN0.watchFor(0x372); //setup a special filter
  
  CAN0.watchFor(0x287); //setup a special filter
  CAN0.watchFor(0x289); //setup a special filter
  CAN0.watchFor(0x299); //setup a special filter
  CAN0.watchFor(0x732); //setup a special filter
  CAN0.watchFor(0x733); //setup a special filter

  CAN0.watchFor(0x521); //IVT_Msg_Result_I
  CAN0.watchFor(0x522); //IVT_Msg_Result_U1
  CAN0.watchFor(0x523); //IVT_Msg_Result_U2
  CAN0.watchFor(0x524); //IVT_Msg_Result_U3

  CAN0.watchFor(0x780); //VCU status
  CAN0.watchFor(0x781); //VCU status
  CAN0.watchFor(0x790); //Fuse status

  CAN0.watchFor(0x377); //DC-DC converter status
  CAN0.watchFor(0x389); //DC-DC converter status
  CAN0.watchFor(0x38A); //DC-DC converter status

  

  CAN0.watchFor(); //then let everything else through anyway
  CAN0.setCallback(0, canRX_351); //callback BMS Limits
  CAN0.setCallback(1, canRX_355); //callback BMS SOC
  CAN0.setCallback(2, canRX_356); //callback BMS Status
  CAN0.setCallback(3, canRX_35A); //callback BMS Warnings
  CAN0.setCallback(4, canRX_373); //callback BMS Low and High
  CAN0.setCallback(5, canRX_372); //callback BMS Info

  CAN0.setCallback(6, canRX_278); //callback Inverter Set function and torque
  CAN0.setCallback(7, canRX_288); //callback Inverter RPM Battery and Torque
  CAN0.setCallback(8, canRX_298); //callback Inverter Temps
  CAN0.setCallback(9, canRX_75A); //callback Inverter current
  CAN0.setCallback(10, canRX_75B); //callback Motor Temps

  CAN0.setCallback(11, canRX_521); //callback current sensor stroom
  CAN0.setCallback(12, canRX_522); //callback current sensor v1
  CAN0.setCallback(13, canRX_523); //callback current sensor v2
  CAN0.setCallback(14, canRX_524); //callback current sensor v3

  CAN0.setCallback(15, canRX_780); //VCU status
  CAN0.setCallback(16, canRX_781); //VCU status
  CAN0.setCallback(17, canRX_790); //Fuse status

  CAN0.setCallback(18, canRX_377);  //DC-DC converter status
  CAN0.setCallback(19, canRX_389);  //DC-DC converter status
  CAN0.setCallback(20, canRX_38A);  //DC-DC converter status


  SetCANTimeout();
  // #endif


}

void loop() {
long us = micros();
long diff = us - prev;


  //zet de 12 volt en 5 volt bus aan
  digitalWrite(OUT1, VCU_Aan);


  //vcu inschakel statemachine
  switch (VCU_State) {
    case 0:
      LEDPettern = LED_SLEEP;
      //als de deur open gaan of contact aan dan VCU aan
      if (ContactAan || DeurContact || (ChargePlugDetected && !ChargeFinished))
        {
          VCU_State = 1;
          LEDPettern = LED_OK;
        }
      break;

    case 1:
      //zet VCU aan en start timer, als contact aan gaat dan naar de volgende case gaan
      VCU_Aan = true;
      //als de deur dicht gaat begin dan met de timer
      if (!DeurContact)
        {
          startMillis = millis();  //initial start time
          VCU_State = 2;
        } 
      if (ContactAan || ChargePlugDetected)
        {
          VCU_State = 3;
        }
      break;
        
    case 2:
        VCU_Aan = true;
        //timer om de vcu weer uit te zetten als het contact niet word aangezet
        currentMillis = millis();  //get the current "time" (actually the number of milliseconds since the program started)
        if (currentMillis - startMillis >= StartPeriod)  //test whether the period has elapsed
        {
          VCU_State = 10;
        }
        if (ContactAan || ChargePlugDetected)
        {
          VCU_State = 3;
        }
      break;
      
    case 3:
        //vcu staat aan
        VCU_Aan = true;
        if (!ContactAan)
        {
          startMillis = millis();  //initial start time
          VCU_State = 4;
        }
      break;

    case 4:
        //uitstappen
        currentMillis = millis();  //get the current "time" (actually the number of milliseconds since the program started)
        
        if (currentMillis - startMillis >= UitstapPeriod)
        {
          if (!DeurContact)
          {
            VCU_State = 10;  
          }
        }
        //als contact in deze tijd weer aan gaan dan weer inschakelen
        if (ContactAan || (ChargePlugDetected && !ChargeFinished))
        {
          VCU_State = 3;
        }
      break;
    case 10:
        //vcu uitzetten en gaan slapen
        VCU_Aan = false;
        VCU_State = 0;
        //voorkom dat die niet direct weer aan gaat
        delay(100);
        #ifdef deepsleep
        //slapen
        Serial.println("Going to sleep now");
        Serial.flush(); 
        delay(1000);
        esp_deep_sleep_start();
        #endif
      break;

      
    default:
      // statements
      break;
  }


    switch(VCU_StartState){
      case 0:
        Inverter_Enable = false;
        if(VCU_Aan){
          VCU_StartState = 1;
        }
      break;
      case 1:
        if (!ReverseRequest && !ForwardRequest && RemContact){
          VCU_StartState = 2;
        }
      break;
      case 2:
        if (ForwardRequest && TPS1 <= 0 && TPS2 <= 0 && BMS_Status == BMS_Ready && !ChargePlugDetected && RemContact) {
          VCU_StartState = 3;
        }
        if (ReverseRequest && TPS1 <= 0 && TPS2 <= 0 && BMS_Status == BMS_Ready && !ChargePlugDetected && RemContact) {
          VCU_StartState = 4;
        }
      break;
      //ga vooruit
      case 3:
        Inverter_Enable = true;
        Reverse = false;
        if (!ForwardRequest){
          VCU_StartState = 0;
        }
      break;
      //ga achteruit
      case 4:
        Inverter_Enable = true;
        Reverse = true;
        if (!ReverseRequest){
          VCU_StartState = 0;
        }
      break;
    default:
      // statements
      break;
    }


    //als de VCU aan staat dan controleren of de inverter gestart mag worden
    if (VCU_Aan)
    {
    //   // if (RemContact && StartPuls && TPS1 <= 0 && TPS2 <= 0 && BMS_Status == BMS_Ready && !ChargePlugDetected)
    //   if (StartPuls && TPS1 <= 0 && TPS2 <= 0 && BMS_Status == BMS_Ready && !ChargePlugDetected)
    //   {
    //     Inverter_Enable = true;
    //     StartPuls = false;
    //   }
    }

    if (VCU_State != 3 || ChargePlugDetected || BMS_Status != BMS_Ready)
    {
      VCU_StartState = 0;
    }

    //zet inverter aan en uit als de VCU in "Enable" staat
    if (Inverter_Enable)
      {
        //0x00,0x02=no inverter response to torque
        //0x03=front motor responds (possibly rear also)
        //0x04=generator only responds to torque
        //0x05=generator and front motor respond to torque.
        function = 3;
      }
    if (!Inverter_Enable)
      {
        function = 0;
      }

  
  

    //waterpomp
    Waterpomp = Inverter_Enable || ChargePlugDetected || motorTemp1 > 50 || motorTemp2 > 50;

    //oliepomp
    // Oliepomp = Inverter_Enable && (TPS > 400 || motorTemp1 > 50 || motorTemp2 > 50);

    //Vacuumpomp
    Vacuumpomp = RemContact;

  //  byte i = 0;
  //  CAN_FRAME message;
  //  if (CAN0.read(message)) {
  
  //    printFrame(&message);
  
  //    // Send out a return message for each one received
  //    // Simply increment message id and data bytes to show proper transmission
  //    // Note: this will double the traffic on the network (provided it passes the filter above)
  // //    message.id++;
  // //    for (i = 0; i < message.length; i++) {
  // //      message.data.uint8[i]++;
  // //    }
  //    //CAN.sendFrame(message);
  //  }



  //   if (CAN0.read(rx1_Frame)) {
  //     Serial.println("berecht op can1: ");
  //     // Print message
  //     Serial.print("ID: ");
  //     Serial.println(rx1_Frame.id,HEX);
  //     Serial.print("Extended: ");
  //     if(rx1_Frame.extended) {
  //       Serial.println("Yes");
  //     } else {
  //       Serial.println("No");
  //     }
  //     Serial.print("Length: ");
  //     Serial.println(rx1_Frame.length,DEC);
  //     for(i = 0;i < rx1_Frame.length; i++) {
  //       Serial.print(rx1_Frame.data.byte[i],HEX);
  //       Serial.print(" ");
  //     }
  //     Serial.println();
  //     Serial.println();



  //   // 	// Send out a return message for each one received
  //   // 	// Simply increment message id and data bytes to show proper transmission
  //   // 	// Note: this will double the traffic on the network (provided it passes the filter above)
  //   // 	rx1_Frame.id++;
  //   // 	for(i = 0;i < rx1_Frame.length; i++) {
  //   // 		rx1_Frame.data.byte[i]++;
  //   // 	}
  //   }

    TaskCounter(TimerInputs, true);
    Inputs();
    TaskCounter(TimerInputs, false);

    TaskCounter(TimerADC_Read, true);
    ADC_Read();
    TaskCounter(TimerADC_Read, false);

    TaskCounter(TimerDebug, true);
    Debug();
    TaskCounter(TimerDebug, false);

    if(VCU_Aan){
      TaskCounter(TimerMsgs100ms, true);
      Msgs100ms();  //fire the 100ms can messages
      TaskCounter(TimerMsgs100ms, false);

      TaskCounter(Timercheckforinput, true);
      checkforinput();
      TaskCounter(Timercheckforinput, false);

      // Outputs();

      
  
      // TaskCounter(TimerDebug, true);
      // Debug();
      // TaskCounter(TimerDebug, false);

      TaskCounter(TimerAC_Charger, true);
      AC_Charger();
      TaskCounter(TimerAC_Charger, false);
    
      TaskCounter(TimerNextionUpdate, true);
      NextionUpdate();
      TaskCounter(TimerNextionUpdate, false);
    
      TaskCounter(TimerNextionListen, true);
      // myNex.NextionListen();
      TaskCounter(TimerNextionListen, false);
    
      // NextionGraphUpdate();

      VCU_Status();

      ACChargerLoop();
      DCDC_Watchdog();
      BatteryResistanceCalc();
      beheerCanBusHerstel();
    }
 
  



  CANCheck();
  


  
  LEDBlink();
  
prev = micros();
if (diff > CycleMax)
  {
    CycleMax = diff;    
  }
// Serial.println(diff);
}
