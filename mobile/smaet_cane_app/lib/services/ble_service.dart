import 'dart:async';
import 'dart:typed_data';

import 'package:flutter_blue_plus/flutter_blue_plus.dart';

enum HazardType {
  none,
  stepDown,
  stepUp,
  obstFront,
  obstSide,
}

class HazardStatus {
  final HazardType type;
  final double distanceM;

  const HazardStatus(this.type, this.distanceM);
}

class BleService {
  static final BleService _instance = BleService._internal();
  factory BleService() => _instance;
  BleService._internal();

  final _hazardCtrl = StreamController<HazardStatus>.broadcast();
  Stream<HazardStatus> get hazardStream => _hazardCtrl.stream;

  BluetoothDevice? _device;
  BluetoothCharacteristic? _hazardChar;
  BluetoothCharacteristic? _navChar;

  Future<void> connect() async {
    if (_device != null) return;

    final scanRes = await FlutterBluePlus.startScan(
      timeout: const Duration(seconds: 5),
      withNames: ['SmartCane'],
    );

    await Future.delayed(const Duration(seconds: 5));
    await FlutterBluePlus.stopScan();

    final devices = FlutterBluePlus.connectedDevices;
    // simple: first device whose name contains SmartCane
    BluetoothDevice? dev;
    for (final d in await devices) {
      if (d.platformName.contains('SmartCane')) {
        dev = d;
        break;
      }
    }

    if (dev == null) {
      final scanned = FlutterBluePlus.scanResults.value;
      for (final r in scanned) {
        if (r.device.platformName.contains('SmartCane')) {
          dev = r.device;
          break;
        }
      }
    }
    if (dev == null) {
      throw Exception('SmartCane not found');
    }

    _device = dev;
    await _device!.connect(autoConnect: false);
    final services = await _device!.discoverServices();

    for (final s in services) {
      if (s.uuid.toString().toLowerCase().contains('fff0')) {
        for (final c in s.characteristics) {
          if (c.uuid.toString().toLowerCase().contains('fff1')) {
            _hazardChar = c;
          } else if (c.uuid.toString().toLowerCase().contains('fff2')) {
            _navChar = c;
          }
        }
      }
    }

    if (_hazardChar != null) {
      await _hazardChar!.setNotifyValue(true);
      _hazardChar!.lastValueStream.listen(_onHazardData);
    }
  }

  void _onHazardData(List<int> data) {
    if (data.length < 3) return;
    final type = data[0];
    final distCm = data[1] | (data[2] << 8);
    final distM = distCm / 100.0;

    HazardType ht = HazardType.none;
    switch (type) {
      case 1:
        ht = HazardType.stepDown;
        break;
      case 2:
        ht = HazardType.stepUp;
        break;
      case 3:
        ht = HazardType.obstFront;
        break;
      case 4:
        ht = HazardType.obstSide;
        break;
    }
    _hazardCtrl.add(HazardStatus(ht, distM));
  }

  Future<void> sendNavCue(int cue) async {
    if (_navChar == null) return;
    await _navChar!.write(Uint8List.fromList([cue]), withoutResponse: true);
  }
}
