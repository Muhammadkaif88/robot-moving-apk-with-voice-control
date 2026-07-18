import 'dart:convert';
import 'dart:typed_data';
import 'package:flutter/material.dart';
import 'package:flutter_bluetooth_serial/flutter_bluetooth_serial.dart';
import 'package:speech_to_text/speech_to_text.dart' as stt;

class ControlScreen extends StatefulWidget {
  final BluetoothConnection connection;
  final BluetoothDevice device;

  const ControlScreen({Key? key, required this.connection, required this.device}) : super(key: key);

  @override
  _ControlScreenState createState() => _ControlScreenState();
}

class _ControlScreenState extends State<ControlScreen> {
  double _speed = 130;
  stt.SpeechToText _speech = stt.SpeechToText();
  bool _isListening = false;
  String _text = 'Press the mic to speak';

  @override
  void initState() {
    super.initState();
    _initSpeech();
  }

  void _initSpeech() async {
    bool available = await _speech.initialize(
      onStatus: (val) => print('onStatus: $val'),
      onError: (val) => print('onError: $val'),
    );
    if (!available) {
      print("Speech recognition not available");
    }
  }

  void _sendCommand(int commandByte) {
    if (widget.connection.isConnected) {
      widget.connection.output.add(Uint8List.fromList([commandByte]));
      widget.connection.output.allSent.then((_) {
        print("Command $commandByte sent");
      });
    }
  }

  void _listen() async {
    if (!_isListening) {
      bool available = await _speech.initialize();
      if (available) {
        setState(() => _isListening = true);
        _speech.listen(
          onResult: (val) {
            setState(() {
              _text = val.recognizedWords.toLowerCase();
              if (val.hasConfidenceRating && val.confidence > 0) {
                // Process the command based on words
                if (_text.contains('forward')) {
                  _sendCommand(1);
                  _stopListeningDelay();
                } else if (_text.contains('back')) {
                  _sendCommand(2);
                  _stopListeningDelay();
                } else if (_text.contains('left')) {
                  _sendCommand(3);
                  _stopListeningDelay();
                } else if (_text.contains('right')) {
                  _sendCommand(4);
                  _stopListeningDelay();
                } else if (_text.contains('stop')) {
                  _sendCommand(5);
                  _stopListeningDelay();
                }
              }
            });
          },
        );
      }
    } else {
      setState(() => _isListening = false);
      _speech.stop();
    }
  }

  void _stopListeningDelay() {
    Future.delayed(Duration(seconds: 1), () {
      if (_isListening) {
        _speech.stop();
        setState(() => _isListening = false);
      }
    });
  }

  @override
  void dispose() {
    if (widget.connection.isConnected) {
      widget.connection.dispose();
    }
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Colors.grey[900],
      appBar: AppBar(
        title: Text('Controlling ${widget.device.name}'),
        backgroundColor: Colors.black,
      ),
      body: SafeArea(
        child: Column(
          children: [
            // Status and Voice
            Padding(
              padding: const EdgeInsets.all(16.0),
              child: Card(
                color: Colors.grey[850],
                child: Padding(
                  padding: const EdgeInsets.all(16.0),
                  child: Row(
                    children: [
                      FloatingActionButton(
                        onPressed: _listen,
                        child: Icon(_isListening ? Icons.mic : Icons.mic_none),
                        backgroundColor: _isListening ? Colors.red : Colors.blue,
                      ),
                      SizedBox(width: 16),
                      Expanded(
                        child: Text(
                          _text,
                          style: TextStyle(color: Colors.white, fontSize: 18),
                        ),
                      ),
                    ],
                  ),
                ),
              ),
            ),
            Spacer(),
            // D-Pad
            Column(
              children: [
                _buildControlButton(Icons.arrow_upward, 'Forward', 1),
                Row(
                  mainAxisAlignment: MainAxisAlignment.center,
                  children: [
                    _buildControlButton(Icons.arrow_back, 'Left', 3),
                    SizedBox(width: 20),
                    _buildStopButton(),
                    SizedBox(width: 20),
                    _buildControlButton(Icons.arrow_forward, 'Right', 4),
                  ],
                ),
                _buildControlButton(Icons.arrow_downward, 'Backward', 2),
              ],
            ),
            Spacer(),
            // Speed Control
            Padding(
              padding: const EdgeInsets.all(24.0),
              child: Column(
                children: [
                  Text(
                    "Speed: ${_speed.toInt()}",
                    style: TextStyle(color: Colors.white, fontSize: 20),
                  ),
                  Slider(
                    value: _speed,
                    min: 21,
                    max: 255,
                    activeColor: Colors.blueAccent,
                    onChanged: (val) {
                      setState(() {
                        _speed = val;
                      });
                    },
                    onChangeEnd: (val) {
                      _sendCommand(val.toInt());
                    },
                  ),
                ],
              ),
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildControlButton(IconData icon, String label, int command) {
    return GestureDetector(
      onTapDown: (_) => _sendCommand(command),
      onTapUp: (_) => _sendCommand(5), // Auto-stop when button released
      onTapCancel: () => _sendCommand(5),
      child: Container(
        margin: EdgeInsets.all(10),
        width: 80,
        height: 80,
        decoration: BoxDecoration(
          color: Colors.blueAccent.withOpacity(0.8),
          shape: BoxShape.circle,
          boxShadow: [
            BoxShadow(
              color: Colors.blueAccent.withOpacity(0.5),
              blurRadius: 10,
              spreadRadius: 2,
            )
          ],
        ),
        child: Icon(icon, size: 40, color: Colors.white),
      ),
    );
  }

  Widget _buildStopButton() {
    return GestureDetector(
      onTap: () => _sendCommand(5),
      child: Container(
        width: 80,
        height: 80,
        decoration: BoxDecoration(
          color: Colors.redAccent.withOpacity(0.8),
          shape: BoxShape.circle,
          boxShadow: [
            BoxShadow(
              color: Colors.redAccent.withOpacity(0.5),
              blurRadius: 10,
              spreadRadius: 2,
            )
          ],
        ),
        child: Icon(Icons.stop, size: 40, color: Colors.white),
      ),
    );
  }
}
