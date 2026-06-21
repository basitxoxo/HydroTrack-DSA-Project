💧 HydroTrack - Water Management Engine

A C++ based Water Distribution and Management System that simulates a city's water supply network using Graph Data Structures and Dijkstra's Algorithm for route optimization.

📌 Project Overview

HydroTrack is a console-based application designed to manage and monitor water distribution across different city zones. The system allows administrators to manage water pipelines, monitor consumption, generate reports, and optimize water supply routes.

The project demonstrates practical implementation of:

• Graph Data Structure (Adjacency List)

• Dijkstra's Shortest Path Algorithm

• Breadth First Search (BFS)

• Min Heap

• Queue Data Structure

• File Handling

• User Authentication System


🚀 Features

👨‍💼 Admin Module

• Admin Login Authentication

• Add New Water Distribution Areas

• Create Pipe Connections Between Areas

• Remove Broken Pipe Connections

• Track Water Consumption

• Generate Water Usage Reports

• Detect Network Failures

• Add New Administrators

• Save Network Data to File

👤 Customer Module

• View Water Distribution Network

• Check Water Availability Status

• View Shortest Water Supply Route

• Explore Connected Areas

🏗️ Data Structures Used

Data Structure	              Purpose

Graph (Adjacency List)	      Represents water distribution network

Min Heap	                    Optimizes Dijkstra's Algorithm

Queue (Doubly Linked List)	  BFS Traversal

Arrays	                      Zone and Distance Storage

Vectors	                      Dynamic Edge Storage

🔍 Algorithms Implemented

Dijkstra's Algorithm

Used for finding the shortest water supply route between zones.

Breadth First Search (BFS)

Used to check network connectivity and traverse all connected areas.

Heap Operations

Custom Min Heap implementation for efficient shortest path calculations.

📂 File Structure

HydroTrack

• main.cpp

• admin.txt

• network_data.txt

• README.md

🌍 Preloaded Areas

The system comes with sample Karachi areas:

• Gulshan Iqbal

• Saddi Town

• Dalmia

• Gulistan Johar

• Karsaz

• Clifton

• Saddar

• Malir
💾 Data Persistence

The system supports file handling to save and load:

• Area Information

• Water Consumption Records

• Pipe Connections

Files Used:

admin.txt

network_data.txt

🔐 Default Admin Credentials

Username: basit

Password: 1234

You can create additional admin accounts from the Admin Dashboard.

📊 Sample Functionalities

• Find shortest route from one area to another.

• Detect disconnected areas in the water network.

• Monitor water consumption.

• Save and load network configurations.

• Generate city-wide water usage reports.

🎯 Learning Outcomes

This project helped demonstrate:

• Graph Theory Applications

• Network Routing Concepts

• Custom Data Structure Implementation

• File Handling in C++

• Object-Oriented Programming

• Real-world Infrastructure Simulation

👨‍💻 Developed By

Abdul Basit

Computer Science Student

📜 License

This project is developed for educational and academic purposes.
