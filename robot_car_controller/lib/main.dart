import 'package:flutter/material.dart';
import 'connection_screen.dart';

void main() {
  runApp(RobotCarApp());
}

class RobotCarApp extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'Robot Car Controller',
      theme: ThemeData.dark().copyWith(
        primaryColor: Colors.blue,
        scaffoldBackgroundColor: Colors.grey[900],
        appBarTheme: AppBarTheme(
          backgroundColor: Colors.black,
        ),
      ),
      home: ConnectionScreen(),
    );
  }
}
