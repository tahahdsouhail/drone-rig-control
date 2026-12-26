/ Code Arduino pour le pilotage du TRMS-3DOF avec capteur encodeur et collecte de données

// Définitions des pins
#define M1 OCR4B // Moteur 1 (CCW)
#define M2 OCR4A // Moteur 2 (CW)
#define Enc_A_v 2 // Encodeur canal A
#define Enc_B_v 3 // Encodeur canal B

// Prototypes des fonctions
void init_PWM3(void);
void init_Interu(void);
void updateEncoder(void);
void int_encoder(void);
void Output_control(void);

// Variables globales

int i_m=0;
float Te =0.01; // Période d'échantillonnage (10 ms)
float t = 0; // Temps (incréments)
float U_v = 0.0; // Commande
float U_h = 0.0; // Tangage
float Vm1; // Commande moteur 1
float Vm2; // Commande moteur 2

float y_v = 0.0; // Angle actuel (degrés)
float y_ref;

float x1=0;
float x1p=0;
float x2=0;
float x2p=0;
float dx1=0;
float dx1p=-0.523;// -30deg
float dx2=0;
float dx2p=0;

float L1= 49.7; // 43.67;
float L2= 3905.8; //968.46;
float Kpx1=100;
float Ti1=100;

float E_v=0;
float E_vp=0;
float Z=0;
float Z_p=0;
float Zs=0;
float z;

float Kx1 = -15.7576; // -18.4556;                       
//float Kx1 = -18.4556;//-17.2750;//-18.7280;//-13.8303; //-16.1853;// -7.1039;//-16.6512;//-12.7306;//-15.2566;//-10.0053;//-2.2544;//1.3835;//-15.4622;//-6.3653;//-17.8451;//-13.1681;//-6.4622;//-16.6512;//-25.4612;//-12.7306;//-26.33;;//-6.5841;;//2.2544;//-6.3653; //-17.2498 ; //-15.5491; //-6.3653;//-17.2498;//-15.5491;//-30.4622;//-6.3653;//-6.3361;//2.9894;//15.4622;//-4.8529;//5.0214;////-15.1710;//-17.2498
float Kx2 = 3.0915;//0.6378;//1.4472;//0.3680;//2.8861;//1.9868;//4.6847// 9.5638;//9.5638;//8.5040;//6.6851;//7.9257;//9.7447;//4.7819;//0.6893;//2.9630;//3.1897;//15.7294;//0.0731; //14.3457;//9.5638;//7.17285;//0.883;//1.1440;//3.70375;//2.0535;//4.7819;//6.6851;//9.7447;//1.5078;//19.1276;//9.5638;//5.92;//1.4749; //6.6851;//4.7819;//1.1440; //2.0535;//; //1.1440 ;//2.0535;//18.7447;//4.7819;//8.5882;//6.1654;//9.7447;//6.3666;//9.1664;////2.8459;//0.3645
float Ki = -1.5136;//-48.9807;//-8.1634;//0.3645;//-36.7355;//-16.3269;//-48.9807;//-16.3269;//-24;//-8.1634;//-36.7355;//-48.9807;//-21.7692;// -27.2115;//// 0.3645; ;
        
// Paramètres du contrôleur

// Paramètres pour test initial
float t1 = 1000;
float pas_ref=(20*3.14/180)/t1;

void setup() {
  Serial.begin(9600);
  int_encoder();
  init_PWM3();
  
  // Initialisation des moteurs
  M1 = 1000; // PWM initial
  M2 = 1000;
  delay(4000); // Attente pour démarrage

  init_Interu();
  sei(); // Activer les interruptions
}

void loop() {
   if (i_m==0)
    {
       Output_control();
       Serial.print(y_v-30); Serial.print(" ");Serial.println(y_ref*180/3.14);//Serial.print(" ");Serial.println(x2);
       i_m=1;
    }
}

ISR(TIMER1_COMPA_vect) 
{
  TCNT0 = 0;
  t += 1;

// Observateur Lunbe
dx2=-15*x1-0.5440*x2+L1*(((y_v-30)*3.14/180)-x1)+0.806*U_v;
dx1=x2+L1*(((y_v-30)*3.14/180)-x1);
x2=x2p+(Kpx1*Te/Ti1)*dx2p;
x1=x1p+(Kpx1*Te/Ti1)*dx1p;

dx1p=dx1;
dx2p=dx2;
x1p=x1;
x2p=x2;


//y_ref =-10*3.14/180;

       if (t <= 2000) 
         {
            y_ref = ((30*3.14/180)/2000)*t-(30*3.14/180);
         }

       if (t <= 5000 && t>2000 ) 
         {
            y_ref = 0;
         }
       if (t <= 8000 && t>5000 ) 
         {
            y_ref += (10*3.14/180)/3000;
         }

       if (t>8000 ) 
         {
            y_ref = 10*3.14/180;
            t=8100;
         }
         
     y_ref=0; 
 // Commande par reteur d'etat
  // U_v=y_ref-Kx1*(y_v*3.14/180)-Kx2*(x2-4.5);

// Commande par reteur d'etat avec action int
    E_v=y_ref-((y_v-30)*3.14/180);
    Z=Z_p+(Kpx1*Te/Ti1)*E_vp ;
     if (Z>=7) 
         {
            Zs = 7;
         }
      if (Z<=-7) 
         {
            Zs = -7;
         }
      if (Z<7 && Z>-7) 
         {
            Zs = Z;
         }
         
    U_v=-Ki*Zs-Kx1*((y_v-30)*3.14/180)-Kx2*(x2-4.5);
    //U_v=0;

  // Mise à jour des variables
dx1p=dx1;
dx2p=dx2;
x1p=x1;
x2p=x2;

E_vp=E_v;
Z_p=Z;


 i_m=0;
}

void Output_control() {
  Vm1 = U_v*0.1 + U_h;
  Vm2 = U_v*0.1 - U_h;
  M1 = 1000 + (200 * Vm1);
  M2 = 1000 + (200 * Vm2);
}

void init_PWM3() {
  DDRH |= 0b00011000; // Configurer les pins comme sorties
  TCCR4A = 0;
  TCCR4B = 0;
  TCCR4A = 0b10100000; // PWM non inversé
  TCCR4B = 0b00010010; // Prescaler = 8, PWM 50 Hz
  ICR4 = 20000; // Fréquence = 50 Hz
}

void init_Interu() {
  cli();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;
  TCCR1B |= (1 << WGM12); // Mode CTC
  TCCR1B |= (1 << CS11) | (1 << CS10); // Prescaler = 64
  OCR1A = 2499; // Interruption toutes les 10 ms (16 MHz / 64 / 2500 = 100 Hz)
  TIMSK1 |= (1 << OCIE1A);
}

void int_encoder() {
  pinMode(Enc_A_v, INPUT_PULLUP);
  pinMode(Enc_B_v, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(Enc_A_v), updateEncoder, CHANGE);
  sei();
}

void updateEncoder() {
  static int oldStateA = 0;
  static int oldStateB = 0;

  int newStateA = digitalRead(Enc_A_v);
  int newStateB = digitalRead(Enc_B_v);

  if (newStateA != oldStateA) {
    if (newStateA != newStateB) {
      y_v += 360.0 / 1230.0; // Incrément
    } else {
      y_v -= 360.0 / 1230.0; // Décrément
    }
  }

  oldStateA = newStateA;
  oldStateB = newStateB;

  if (y_v >= 360.0) {
    y_v -= 360.0;
  } else if (y_v < -360.0) {
    y_v += 360.0;
  }
}
