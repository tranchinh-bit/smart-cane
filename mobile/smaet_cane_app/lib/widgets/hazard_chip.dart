import 'package:flutter/material.dart';
import '../services/ble_service.dart';

class HazardChip extends StatelessWidget {
  final HazardStatus status;
  const HazardChip({super.key, required this.status});

  Color _color(HazardType t) {
    switch (t) {
      case HazardType.none:
        return Colors.green;
      case HazardType.stepDown:
      case HazardType.stepUp:
        return Colors.orange;
      case HazardType.obstFront:
      case HazardType.obstSide:
        return Colors.red;
    }
  }

  String _label(HazardStatus h) {
    switch (h.type) {
      case HazardType.none:
        return 'An toàn';
      case HazardType.stepDown:
        return 'Bậc xuống ${h.distanceM.toStringAsFixed(2)}m';
      case HazardType.stepUp:
        return 'Bậc lên ${h.distanceM.toStringAsFixed(2)}m';
      case HazardType.obstFront:
        return 'Vật cản trước ${h.distanceM.toStringAsFixed(2)}m';
      case HazardType.obstSide:
        return 'Vật cản bên ${h.distanceM.toStringAsFixed(2)}m';
    }
  }

  @override
  Widget build(BuildContext context) {
    return Chip(
      avatar: CircleAvatar(
        backgroundColor: _color(status.type),
      ),
      label: Text(
        _label(status),
        style: const TextStyle(fontSize: 16),
      ),
      padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 8),
    );
  }
}
