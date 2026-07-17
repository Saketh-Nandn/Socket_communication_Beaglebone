/*
  TCP Socket Client — Java (runs on a regular computer)
  ------------------------------------------------------
  This is the client side of the same client-server message exchange.
  It connects to the BeagleBone Black's IP address over TCP/IP, then
  goes back and forth exchanging text messages with the server until
  either side sends "exit".

  Compile:
      javac Client.java

  Run (replace with your BeagleBone Black's actual IP address):
      java Client 192.168.1.50
*/

import java.io.*;
import java.net.*;

public class Client {

    static final int PORT = 5050;

    public static void main(String[] args) {
        if (args.length < 1) {
            System.out.println("Usage: java Client <server-ip-address>");
            return;
        }

        String serverIp = args[0];

        try (
            Socket socket = new Socket(serverIp, PORT);
            BufferedReader in = new BufferedReader(new InputStreamReader(socket.getInputStream()));
            PrintWriter out = new PrintWriter(socket.getOutputStream(), true);
            BufferedReader consoleInput = new BufferedReader(new InputStreamReader(System.in));
        ) {
            System.out.println("Connected to server at " + serverIp + ":" + PORT);

            while (true) {
                // Send a message to the server
                System.out.print("You: ");
                String message = consoleInput.readLine();
                out.println(message);

                if (message.equalsIgnoreCase("exit")) {
                    break;
                }

                // Wait for the server's reply
                String reply = in.readLine();
                if (reply == null || reply.equalsIgnoreCase("exit")) {
                    System.out.println("Server ended the conversation.");
                    break;
                }
                System.out.println("Server says: " + reply);
            }

        } catch (UnknownHostException e) {
            System.out.println("Could not find host: " + serverIp);
        } catch (IOException e) {
            System.out.println("Connection error: " + e.getMessage());
        }

        System.out.println("Client closed.");
    }
}
