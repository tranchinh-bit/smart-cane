import 'package:permission_handler/permission_handler.dart';

class LocationService {
  static Future<bool> ensurePermissions() async {
    final status = await Permission.locationWhenInUse.status;
    if (status.isGranted) return true;

    final req = await Permission.locationWhenInUse.request();
    return req.isGranted;
  }
}
