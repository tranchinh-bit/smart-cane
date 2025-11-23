import 'package:flutter/material.dart';
import '../services/ble_service.dart';
import '../widgets/hazard_chip.dart';
import 'map_screen.dart';

class HomeScreen extends StatefulWidget {
  const HomeScreen({super.key});

  @override
  State<HomeScreen> createState() => _HomeScreenState();
}

class _HomeScreenState extends State<HomeScreen> {
  final BleService _ble = BleService();
  HazardStatus _lastHazard = const HazardStatus(HazardType.none, 0);
  bool _connecting = false;
  String _status = 'Disconnected';

  @override
  void initState() {
    super.initState();
    _ble.hazardStream.listen((h) {
      setState(() {
        _lastHazard = h;
      });
    });
  }

  Future<void> _connect() async {
    setState(() {
      _connecting = true;
      _status = 'Connecting...';
    });
    try {
      await _ble.connect();
      setState(() {
        _status = 'Connected';
      });
    } catch (e) {
      setState(() {
        _status = 'Error: $e';
      });
    } finally {
      setState(() {
        _connecting = false;
      });
    }
  }

  String _hazardText(HazardStatus h) {
    switch (h.type) {
      case HazardType.stepDown:
        return 'Bậc xuống ~${h.distanceM.toStringAsFixed(2)} m';
      case HazardType.stepUp:
        return 'Bậc lên ~${h.distanceM.toStringAsFixed(2)} m';
      case HazardType.obstFront:
        return 'Vật cản phía trước ~${h.distanceM.toStringAsFixed(2)} m';
      case HazardType.obstSide:
        return 'Vật cản bên cạnh ~${h.distanceM.toStringAsFixed(2)} m';
      case HazardType.none:
      default:
        return 'An toàn';
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: const Text('Smart Cane'),
        actions: [
          IconButton(
            icon: const Icon(Icons.map),
            onPressed: () {
              Navigator.of(context).push(
                MaterialPageRoute(builder: (_) => const MapScreen()),
              );
            },
          ),
        ],
      ),
      body: Padding(
        padding: const EdgeInsets.all(16),
        child: Column(
          children: [
            ListTile(
              leading: Icon(
                _status == 'Connected'
                    ? Icons.bluetooth_connected
                    : Icons.bluetooth_disabled,
              ),
              title: Text(_status),
              trailing: ElevatedButton(
                onPressed: _connecting ? null : _connect,
                child: _connecting
                    ? const SizedBox(
                        width: 16,
                        height: 16,
                        child: CircularProgressIndicator(strokeWidth: 2),
                      )
                    : const Text('Connect'),
              ),
            ),
            const SizedBox(height: 16),
            HazardChip(status: _lastHazard),
            const Spacer(),
            Row(
              mainAxisAlignment: MainAxisAlignment.spaceAround,
              children: [
                FilledButton.icon(
                  onPressed: () => _ble.sendNavCue(1),
                  icon: const Icon(Icons.turn_left),
                  label: const Text('Rẽ trái'),
                ),
                FilledButton.icon(
                  onPressed: () => _ble.sendNavCue(2),
                  icon: const Icon(Icons.turn_right),
                  label: const Text('Rẽ phải'),
                ),
                FilledButton.icon(
                  onPressed: () => _ble.sendNavCue(3),
                  icon: const Icon(Icons.straight),
                  label: const Text('Đi thẳng'),
                ),
              ],
            ),
            const SizedBox(height: 16),
          ],
        ),
      ),
    );
  }
}
