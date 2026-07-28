// #ifdef DeviceType_Logger || DeviceType_VCU
void CAN_Receive(){
  byte buffer;
  if(ESP32Can.readFrame(rx_Frame, 0)){
  // if (ESP32CAN_OK == ESP32Can.CANReadFrame(&rx_Frame)) { 
    switch (rx_Frame.identifier) {
    //callback BMS Limits
    case 0x351:
      CANMillisCalculator(&CANTimer_351);
    break;

    //callback BMS SOC
    case 0x355:
      CANMillisCalculator(&CANTimer_355);
      BMS_SOC = ((rx_Frame.data[1] * 256) + rx_Frame.data[0]);
    break;

    //callback BMS Status
    case 0x356:
      CANMillisCalculator(&CANTimer_356);
      BMS_Voltage = (rx_Frame.data[3] << 24) + (rx_Frame.data[2] << 16) + (rx_Frame.data[1] << 8) + (rx_Frame.data[0] << 0);
      BMS_Current = (rx_Frame.data[7] << 24) + (rx_Frame.data[6] << 16) + (rx_Frame.data[5] << 8) + (rx_Frame.data[4] << 0);
      BMS_Power = (float(BMS_Voltage) / 1000) * (float(BMS_Current) / 1000);
    break;

    //callback BMS Warnings
    case 0x35A:
      CANMillisCalculator(&CANTimer_35A);
    break;

    //callback BMS Low and High
    case 0x373:
      CANMillisCalculator(&CANTimer_373);
      BMS_MinCellVoltage = ((rx_Frame.data[1] * 256) + rx_Frame.data[0]);
      BMS_MaxCellVoltage = ((rx_Frame.data[3] * 256) + rx_Frame.data[2]);
      BMS_MinTemperature = ((rx_Frame.data[5] * 256) + rx_Frame.data[4]) - 273;
      BMS_MaxTemperature = ((rx_Frame.data[7] * 256) + rx_Frame.data[6]) - 273;
    break;

    //callback BMS Info hoi
    case 0x372:
      CANMillisCalculator(&CANTimer_372);
      BMS_ConnectedModules = ((rx_Frame.data[1] * 256) + rx_Frame.data[0]);
      BMS_Status = rx_Frame.data[4];
      switch (BMS_Status)
      {
        case (BMS_Boot):
          BMS_StatusTXT = " Boot ";
          break;

        case (BMS_Ready):
          BMS_StatusTXT = " Ready ";
          break;

        case (BMS_Precharge):
          BMS_StatusTXT = " Precharge ";
          break;

        case (BMS_Drive):
          if (!Inverter_Enable){
            BMS_StatusTXT = " Ready ";
          }
          else
          {
            BMS_StatusTXT = " Drive ";
          }
          break;

        case (BMS_Charge):
          BMS_StatusTXT = " Charge ";
          break;

        case (BMS_Error):
          BMS_StatusTXT = " Error ";
          break;
      }
    break;


    // Inverter Set status
    case 0x278:
      CANMillisCalculator(&CANTimer_278);
      if (rx_Frame.data[6] > 0)
        {
          InverterInDrive = true;
        }
        else
        {
          InverterInDrive = false;
        } 
    break;
    
    // Inverter RPM Battery and Torque
    case 0x289:
      CANMillisCalculator(&CANTimer_28B);
      motorTorque = ((((rx_Frame.data[0] * 256) + rx_Frame.data[1]) - 10000) / 10); // Motor Torque -200 / + 200nm
      motorRPM = (rx_Frame.data[2] * 256 + rx_Frame.data[3] - 20000);               // 289_RrRPM,Rear RPM,220289,C*256+D-20000,-10000,10000,RPM,
      motorHVbatteryVolts = (rx_Frame.data[4] * 256 + rx_Frame.data[5]);            // Inverter HV
      motorPower = float(motorTorque *  motorRPM / 9.5488);
    break;

    // Inverter Temps
    case 0x299:
      CANMillisCalculator(&CANTimer_298);
      // inverter Temps
      inverterTemp1 = (rx_Frame.data[1] - 40);
      inverterTemp2 = (rx_Frame.data[4] - 40);

      avgInverterTemp = (inverterTemp1 + inverterTemp2) / 2;
    break;

    // Inverter current
    case 0x732:
      CANMillisCalculator(&CANTimer_734);
      // inverter Current
      motorCurrent1 = (rx_Frame.data[0] * 256 + rx_Frame.data[1] - 1000);
      motorCurrent2 = (rx_Frame.data[2] * 256 + rx_Frame.data[3] - 1000);
    break; 

    // motor Temps
    case 0x733:
      CANMillisCalculator(&CANTimer_735);
      // inverter Temps
      motorTemp1 = (rx_Frame.data[0] - 40);
      motorTemp2 = (rx_Frame.data[2] - 40);
      avgMotorTemp = (motorTemp1 + motorTemp2) / 2;
    break;

    
    case 0x521:
      CANMillisCalculator(&CANTimer_521);  
      Miliamps = (rx_Frame.data[5] << 24) + (rx_Frame.data[4] << 16) + (rx_Frame.data[3] << 8) + (rx_Frame.data[2] << 0);
      BMS_Power = ((float(Miliamps) / 1000) * float(Voltage1)) / 1000;
    break;
    
    case 0x522:
      CANMillisCalculator(&CANTimer_522);
      Voltage1 =  (rx_Frame.data[5] << 24) + (rx_Frame.data[4] << 16) + (rx_Frame.data[3] << 8) + (rx_Frame.data[2] << 0);
      BMS_Power = ((float(Miliamps) / 1000) * float(Voltage1)) / 1000;
      SOC = map((float(Voltage1)/96),3400, 4150, 0, 100);
    break;

    case 0x523:
      CANMillisCalculator(&CANTimer_523);
      Voltage2 =  (rx_Frame.data[5] << 24) + (rx_Frame.data[4] << 16) + (rx_Frame.data[3] << 8) + (rx_Frame.data[2] << 0); 
    break;

    case 0x524:
      CANMillisCalculator(&CANTimer_524);
      Voltage3 =  (rx_Frame.data[5] << 24) + (rx_Frame.data[4] << 16) + (rx_Frame.data[3] << 8) + (rx_Frame.data[2] << 0);
    break; 

    // VCU status
    case 0x780:
      CANMillisCalculator(&CANTimer_780);
      buffer = rx_Frame.data[0]; 
      // Serial.print("VCU_State: ");
      // Serial.println(buffer);
      // ContactAan = (buffer && 1);
      // DeurContact = ((buffer >> 1) & 1);
      // Inverter_Enable = ((buffer >> 2) & 1);
      // StartPuls = ((buffer >> 3) & 1);
      // RemContact = ((buffer >> 4) & 1);
      // ChargePlugDetected = ((buffer >> 5) & 1);
    break;

    // Fuse status
    case 0x790:
      CANMillisCalculator(&CANTimer_790);
      buffer = rx_Frame.data[0]; 
      // Serial.print("Fuse_State: ");
      // Serial.println(buffer);
      //  = (buffer && 1);
      //  = ((buffer >> 1) & 1);
      //  = ((buffer >> 2) & 1);
      //  = ((buffer >> 3) & 1);
      //  = ((buffer >> 4) & 1);
      Dash_licht_Button = ((buffer >> 5) & 1);
    break;

    // Fuse status2
    case 0x781:
      CANMillisCalculator(&CANTimer_781);
      CAN781RX[0] = rx_Frame.data[0];
      CAN781RX[1] = rx_Frame.data[1];
      CAN781RX[2] = rx_Frame.data[2];
      CAN781RX[3] = rx_Frame.data[3];
      CAN781RX[4] = rx_Frame.data[4];
      CAN781RX[5] = rx_Frame.data[5];
      CAN781RX[6] = rx_Frame.data[6];
      CAN781RX[7] = rx_Frame.data[7];
    break;



    //DC-DC converter status
    case 0x377:
      LV_Volts = ((rx_Frame.data[0]<<8) | (rx_Frame.data[1]))*0.01;
      LV_Amps = ((rx_Frame.data[2]<<8) | (rx_Frame.data[3]))*0.1;
      temp_1 = rx_Frame.data[4]-45;//degC bias -45
      temp_2 = rx_Frame.data[5]-45;//degC bias -45
      temp_3 = rx_Frame.data[6]-45;//degC bias -45
    break;

    //DC-DC converter status
    case 0x389:
      ACVolts = rx_Frame.data[1]; //AC voltage measured at charger. Scale 1 to 1.
      ACAmps = rx_Frame.data[6] * 0.1; //Current in Amps from mains. scale 0.1.
      DCAmps = rx_Frame.data[2] * 0.1; //Current in Amps from charger to battery. scale 0.1.
    break;

    //DC-DC converter status
    case 0x38A:
      chgStatus = rx_Frame.data[4];
      evseDuty = rx_Frame.data[3];
      dcBusV = rx_Frame.data[2];// Volts scale 2
      temp_4 = rx_Frame.data[0]-45;//degC bias -45
      temp_5 = rx_Frame.data[1]-45;//degC bias -45
    break;

    }
  }
}


  //zet de timeout waarden voor de can berichten
  void SetCANTimeout()
  {
    CANTimer_321.Timeout = 2000;
    CANTimer_322.Timeout = 2000;
    CANTimer_323.Timeout = 2000;
    CANTimer_324.Timeout = 2000;
    CANTimer_351.Timeout = 2000;
    CANTimer_355.Timeout = 2000;
    CANTimer_356.Timeout = 2000;
    CANTimer_35A.Timeout = 2000;
    CANTimer_373.Timeout = 2000;
    CANTimer_372.Timeout = 2000;
    CANTimer_278.Timeout = 1000;
    CANTimer_28B.Timeout = 1000;
    CANTimer_298.Timeout = 1000;
    CANTimer_734.Timeout = 1000;
    CANTimer_735.Timeout = 1000;
    CANTimer_108.Timeout = 2000;
    CANTimer_109.Timeout = 2000;
    CANTimer_110.Timeout = 2000;
    CANTimer_780.Timeout = 2000;
    CANTimer_781.Timeout = 2000;
    CANTimer_790.Timeout = 2000;
    CANTimer_3B4.Timeout = 2000;
  }

  //
  void CANCheck()
  {
    CANCheckAlive(&CANTimer_321);
    CANCheckAlive(&CANTimer_322);
    CANCheckAlive(&CANTimer_323);
    CANCheckAlive(&CANTimer_324);
    CANCheckAlive(&CANTimer_351);
    CANCheckAlive(&CANTimer_355);
    CANCheckAlive(&CANTimer_356);
    CANCheckAlive(&CANTimer_35A);
    CANCheckAlive(&CANTimer_373);
    CANCheckAlive(&CANTimer_372);
    CANCheckAlive(&CANTimer_278);
    CANCheckAlive(&CANTimer_28B);
    CANCheckAlive(&CANTimer_298);
    CANCheckAlive(&CANTimer_734);
    CANCheckAlive(&CANTimer_735);
    CANCheckAlive(&CANTimer_108);
    CANCheckAlive(&CANTimer_109);
    CANCheckAlive(&CANTimer_110);
    CANCheckAlive(&CANTimer_780);
    CANCheckAlive(&CANTimer_781);
    CANCheckAlive(&CANTimer_790);
    CANCheckAlive(&CANTimer_3B4);

    BMSOnline = CANTimer_355.Online && CANTimer_356.Online && CANTimer_373.Online && CANTimer_372.Online;
    CurrentSensorOnline = true;//CANTimer_321.Online && CANTimer_322.Online && CANTimer_323.Online && CANTimer_324.Online;
    
    if(!CANTimer_351.Online)
    {

    }

    if(!CANTimer_355.Online)
    {
      BMS_SOC = 0;
    }

    if(!CANTimer_356.Online)
    {
      BMS_Voltage = 0;
      BMS_Current = 0;
    }

    if(!CANTimer_35A.Online)
    {
      
    }

    if(!CANTimer_373.Online)
    {
      BMS_MinCellVoltage = 0;
      BMS_MaxCellVoltage = 0;
      BMS_MinTemperature = 0;
      BMS_MaxTemperature = 0;
    }

    if(!CANTimer_372.Online)
    {
      BMS_ConnectedModules = 0;
      BMS_Status = 0;
    }

    if(!CANTimer_28B.Online)
    {
      motorTorque = 0;
      motorRPM = 0;
      motorHVbatteryVolts = 0;
    }

    if(!CANTimer_298.Online)
    {
      motorTempPeak = 0;
      inverterTemp1 = 0;
      inverterTemp2 = 0;
    }

    if(!CANTimer_734.Online)
    {
      motorCurrent1 = 0;
      motorCurrent2 = 0 ;
    }

    if(!CANTimer_735.Online)
    {
      motorTemp1 = 0;
      motorTemp2 = 0;
      avgMotorTemp = 0;
    }



    

  }
// #endif