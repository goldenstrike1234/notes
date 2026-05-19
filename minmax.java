import java.util.Random;

public class minmax {
    public static void main (String args[]){

           int [] data = new int[1000000];
              Random rand = new Random();
              for (int i = 0; i < data.length; i++) {
                     data[i]= rand.nextInt(1000000);

              }
              int min = data[0];
                int max = data[0];
                for (int i = 1; i < data.length; i++) {
                         if (data[i] < min) {
                                min = data[i];
                         }
                         if (data[i] > max) {
                                max = data[i];
                         }      

                        }
                System.out.println("Min: " + min);
                System.out.println("Max: " + max);
                
    } 
}