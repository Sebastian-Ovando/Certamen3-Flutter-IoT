import 'package:flutter/material.dart';
import 'package:firebase_auth/firebase_auth.dart';
import 'package:firebase_database/firebase_database.dart';

class HomeScreen extends StatefulWidget {
  const HomeScreen({super.key});
  @override
  State<HomeScreen> createState() => _HomeScreenState();
}

class _HomeScreenState extends State<HomeScreen> {
  final String? userId = FirebaseAuth.instance.currentUser?.uid;
  final DatabaseReference _dbRef = FirebaseDatabase.instance.ref();

  Future<void> _handleLogout() async {
    await FirebaseAuth.instance.signOut();
  }

  Future<void> _handleReset() async {
    if (userId == null) return;
    try {
      final resetPath = 'usuarios/$userId/comandos/reset';
      await _dbRef.child(resetPath).set(true); // Envía 'true' al reset
    } catch (e) {
      print(e);
    }
  }

  @override
  Widget build(BuildContext context) {
    if (userId == null) {
      return Scaffold(body: const Center(child: Text('Error: No logueado.')));
    }

    final DatabaseReference conteoRef =
        _dbRef.child('usuarios/$userId/datos/conteo_actual');

    return Scaffold(
      appBar: AppBar(
        title: const Text('Mi Panel IoT'),
        actions: [
          IconButton(icon: const Icon(Icons.logout), onPressed: _handleLogout),
        ],
      ),
      body: Center(
        child: Column(
          mainAxisAlignment: MainAxisAlignment.center,
          children: [
            const Text('Conteo Actual:', style: TextStyle(fontSize: 22)),
            const SizedBox(height: 20),
            StreamBuilder( // Lee el conteo en tiempo real
              stream: conteoRef.onValue,
              builder: (context, AsyncSnapshot<DatabaseEvent> snapshot) {
                if (snapshot.connectionState == ConnectionState.waiting) {
                  return const CircularProgressIndicator();
                }
                if (!snapshot.hasData || snapshot.data?.snapshot.value == null) {
                  return const Text('0', style: TextStyle(fontSize: 70));
                }
                final conteo = snapshot.data!.snapshot.value;
                return Text('$conteo', style: const TextStyle(fontSize: 70));
              },
            ),
            const SizedBox(height: 50),
            ElevatedButton(
              onPressed: _handleReset,
              style: ElevatedButton.styleFrom(backgroundColor: Colors.red[700]),
              child: const Text('Resetear Conteo', style: TextStyle(color: Colors.white)),
            ),
          ],
        ),
      ),
    );
  }
}
