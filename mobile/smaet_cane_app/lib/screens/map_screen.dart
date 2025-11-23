import 'package:flutter/material.dart';
import 'package:google_maps_flutter/google_maps_flutter.dart';
import '../services/location_service.dart';

class MapScreen extends StatefulWidget {
  const MapScreen({super.key});

  @override
  State<MapScreen> createState() => _MapScreenState();
}

class _MapScreenState extends State<MapScreen> {
  GoogleMapController? _controller;
  LatLng _center = const LatLng(10.762622, 106.660172); // SG demo

  @override
  void initState() {
    super.initState();
    LocationService.ensurePermissions();
    // TODO: sau này lấy vị trí thật từ cane (GPS + BLE)
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text('Vị trí gậy')),
      body: GoogleMap(
        initialCameraPosition: CameraPosition(
          target: _center,
          zoom: 15,
        ),
        onMapCreated: (c) => _controller = c,
        markers: {
          Marker(
            markerId: const MarkerId('cane'),
            position: _center,
            infoWindow: const InfoWindow(title: 'Smart Cane'),
          ),
        },
      ),
    );
  }
}
