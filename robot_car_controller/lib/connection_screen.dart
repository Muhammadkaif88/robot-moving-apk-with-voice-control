import 'package:flutter/material.dart';
import 'package:flutter_bluetooth_serial/flutter_bluetooth_serial.dart';
import 'package:permission_handler/permission_handler.dart';
import 'control_screen.dart';

class ConnectionScreen extends StatefulWidget {
  @override
  _ConnectionScreenState createState() => _ConnectionScreenState();
}

class _ConnectionScreenState extends State<ConnectionScreen> {
  BluetoothState _bluetoothState = BluetoothState.UNKNOWN;
  List<BluetoothDevice> _devicesList = [];
  bool _isConnecting = false;

  @override
  void initState() {
    super.initState();
    _requestPermissions();
    FlutterBluetoothSerial.instance.state.then((state) {
      setState(() {
        _bluetoothState = state;
      });
    });

    FlutterBluetoothSerial.instance.onStateChanged().listen((BluetoothState state) {
      setState(() {
        _bluetoothState = state;
        if (_bluetoothState == BluetoothState.STATE_ON) {
          _getPairedDevices();
        }
      });
    });
  }

  void _requestPermissions() async {
    await [
      Permission.bluetooth,
      Permission.bluetoothConnect,
      Permission.bluetoothScan,
      Permission.location,
      Permission.microphone,
    ].request();
    _getPairedDevices();
  }

  void _getPairedDevices() async {
    try {
      List<BluetoothDevice> devices = await FlutterBluetoothSerial.instance.getBondedDevices();
      setState(() {
        _devicesList = devices;
      });
    } catch (e) {
      print("Error getting devices: $e");
    }
  }

  void _connectToDevice(BluetoothDevice device) async {
    setState(() {
      _isConnecting = true;
    });

    try {
      BluetoothConnection connection = await BluetoothConnection.toAddress(device.address);
      setState(() {
        _isConnecting = false;
      });
      Navigator.push(
        context,
        MaterialPageRoute(
          builder: (context) => ControlScreen(connection: connection, device: device),
        ),
      ).then((_) {
        // Disconnect when returning
        connection.dispose();
      });
    } catch (e) {
      setState(() {
        _isConnecting = false;
      });
      ScaffoldMessenger.of(context).showSnackBar(
        SnackBar(content: Text('Cannot connect to device. Make sure it is turned on and in range.')),
      );
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('Connect to Robot Car'),
        actions: [
          IconButton(
            icon: Icon(Icons.refresh),
            onPressed: _getPairedDevices,
          )
        ],
      ),
      body: Column(
        children: [
          SwitchListTile(
            title: Text('Enable Bluetooth'),
            value: _bluetoothState.isEnabled,
            onChanged: (bool value) {
              future() async {
                if (value)
                  await FlutterBluetoothSerial.instance.requestEnable();
                else
                  await FlutterBluetoothSerial.instance.requestDisable();
              }
              future().then((_) {
                setState(() {});
              });
            },
          ),
          ListTile(
            title: Text(
              "Paired Devices",
              style: TextStyle(fontWeight: FontWeight.bold, fontSize: 18),
            ),
          ),
          Expanded(
            child: _devicesList.isEmpty
                ? Center(child: Text("No paired devices found.\nPlease pair HC-05 in Android settings."))
                : ListView.builder(
                    itemCount: _devicesList.length,
                    itemBuilder: (context, index) {
                      BluetoothDevice device = _devicesList[index];
                      return ListTile(
                        leading: Icon(Icons.bluetooth),
                        title: Text(device.name ?? "Unknown Device"),
                        subtitle: Text(device.address),
                        trailing: ElevatedButton(
                          child: Text("Connect"),
                          onPressed: _isConnecting ? null : () => _connectToDevice(device),
                        ),
                      );
                    },
                  ),
          ),
          if (_isConnecting)
            Padding(
              padding: const EdgeInsets.all(16.0),
              child: CircularProgressIndicator(),
            ),
        ],
      ),
    );
  }
}
