#include <Servo.h>
#include <NewPing.h>
#include <ros.h>
#include <std_msgs/Float32.h>

// Motor pins
int8_t ena = 5, in1 = 6, in2 = 7;
int8_t enb = 10, in3 = 8, in4 = 9;

// Ultrasonic
#define TRIGGER_PIN 12
#define ECHO_PIN 11
#define MAX_DISTANCE 300
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

// Servo
Servo myservo;

// ROS2
ros::NodeHandle nh;
std_msgs::Float32 distance_msg;
ros::Publisher dist_pub("/ultrasonic_distance", &distance_msg);

float distance;
float distance_arr[2] = {};    // left and right distances
String distance_dir[2] = {};   // left and right direction names


void setup() {
  pinMode(ena, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(enb, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);
  
  myservo.attach(13);
  Serial.begin(9600);

  nh.initNode();
  nh.advertise(dist_pub);
}

// Motor functions
void moveForward(int8_t speed) {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW); analogWrite(ena, speed);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW); analogWrite(enb, speed);
}
void moveBackward(int8_t speed) {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH); analogWrite(ena, speed);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH); analogWrite(enb, speed);
}
void turnLeft(int8_t speed) {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH); analogWrite(ena, speed);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW); analogWrite(enb, speed);
}
void turnRight(int8_t speed) {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW); analogWrite(ena, speed);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH); analogWrite(enb, speed);
}
void stopMotors() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
  analogWrite(ena, 0); analogWrite(enb, 0);
}

//Get and publish distance
float getDistance() {
  unsigned int uS = sonar.ping();
  float distance_cm = uS / US_ROUNDTRIP_CM;
  return distance_cm;
}

//Servo turn function
//Pass 0 for Left scan and 120 for Right scan
void servoSweep(byte angle) {
  myservo.write(angle);
  delay(200);
}


void loop() {

  distance = getDistance();
  //Publish distance
  distance_msg.data = distance;
  dist_pub.publish(&distance_msg);


  // Autonomous movement
  if(distance < 20 && distance > 3) { // obstacle detected
    stopMotors();
    delay(200);
    moveBackward(100);
    delay(500);

    // Left scan
    servoSweep(0);
    distance_arr[0] = getDistance();
    distance_dir[0] = "left";

    // Right scan
    servoSweep(120);
    distance_arr[1] = getDistance();
    distance_dir[1] = "right";

    // Compare left and right
    if (distance_arr[1] > distance_arr[0]) {
      float tempVal = distance_arr[1];
      distance_arr[1] = distance_arr[0];
      distance_arr[0] = tempVal;

      String temp = distance_dir[1];
      distance_dir[1] = distance_dir[0];
      distance_dir[0] = temp;
    }

    distance = distance_arr[0];

    if(distance_dir[0] == "left"){
      turnLeft(100);
      delay(200);
    } else if (distance_dir[0] == "right") {
      turnRight(200);
    }

    delay(500);
  } else {
    moveForward(100);
  }

  nh.spinOnce();
  delay(100);
}
