#include<iostream>
#include<cmath>
#include<thread>
#include<chrono>
#include<limits>
#include<vector>

using namespace std;

double r = 1.0;
double R = 5.0;
double theta = 0.0;
double phi = 0.0;
double dtheta = 0.01;
double dphi = 0.01;
double x;
double y;
double z;
double angle = 0.0;

double inf = numeric_limits<double>::infinity();

const string ascii = ".,~:;=!*#$@";
const int ascii_size = ascii.size();

const int width = 80;
const int height = 25;
char output[width*height];
double depth[width*height];

vector<vector<double>> rot_x(double a){
  return {
  {1,0,0},
  {0,cos(a),-sin(a)},
  {0,sin(a),cos(a)}
};
}
  
vector<vector<double>> rot_y(double a){
  return {
  {cos(a),0,sin(a)},
  {0,1,0},
  {-sin(a),0,cos(a)}
};
}

vector<vector<double>> rot_z(double a){
  return {
  {cos(a),-sin(a),0},
  {sin(a),cos(a),0},
  {0,0,1}
};
}

vector<double> pos = {(R + r*cos(phi))*cos(theta),(R + r*cos(phi))*sin(theta),r*sin(phi)};

vector<vector<double>> matrix_mul(vector<vector<double>> A,vector<vector<double>> B, int dimx, int dimy){
  vector<vector<double>> result = {
    {0,0,0},
    {0,0,0},
    {0,0,0}
  };
  
  for(int row = 0; row < dimx; row++){
    for(int col = 0; col < dimy; col++){
      for(int dummy = 0; dummy < dimx; dummy++){
	result[row][col] += A[row][dummy]*B[dummy][col];
      }
    }
  }

  return result;
}

vector<double> vec_matrix_mul(vector<vector<double>> M, vector<double> v,int size){
  vector<double> result = {0,0,0};

  for(int i = 0; i < size; i++){
    for(int j = 0; j < size; j++){
      result[i] += M[i][j]*v[j];
    }
  }
  return result;
}

int main(){
  while(true){
    
  for(int i = 0; i < width*height; i++){
    depth[i] = -inf;
  }
  fill(output,output + width*height, ' ');
  
  auto R_xyz = matrix_mul(rot_z(angle),matrix_mul(rot_y(2*angle),rot_x(3*angle),3,3),3,3);

  vector<double> point = {(R + r*cos(phi))*cos(theta),(R + r*cos(phi))*sin(theta),r*sin(phi)};
  vector<double> rotated = {0,0,0};

  for(theta = 0.0; theta < 2*M_PI; theta += dtheta){
    for(phi = 0.0; phi < 2*M_PI; phi += dphi){
      point = {(R + r*cos(phi))*cos(theta),(R + r*cos(phi))*sin(theta),r*sin(phi)};
      rotated = vec_matrix_mul(R_xyz,point,3);

      double distance = 10.0;
      double scale = 15.0;

      int screen_x = (int)(width/2 + scale*rotated[0]/(rotated[2] + distance));
      int screen_y = (int)(height/2 - scale*rotated[1]/(rotated[2] + distance));
     
      if(screen_x >= 0 && screen_x < width && screen_y >= 0 && screen_y < height){
	double luminance = (rotated[2] + 6.0)/12.0;
	if(luminance >= 0 && luminance < 1){
	  int index = (int)(luminance * (ascii_size - 1));
	  int pixel = screen_y * width + screen_x;

	  if(rotated[2] > depth[pixel]){
	    depth[pixel] = rotated[2];
	    output[pixel] = ascii[index];
	  }
    }
  }
}
}

  for(int i = 0; i < height; i++){
    for(int j = 0; j < width; j++){
      cout << output[i*width + j];
  }
    cout << "\n";
  }

  this_thread::sleep_for(chrono::milliseconds(5));
  angle += 0.05;
  cout << "\033[H";
  cout.flush();
  }
  
  return 0;
}
