import 'package:firebase_auth/firebase_auth.dart';
import 'package:flutter/material.dart';
import 'package:evaluacion_3/screens/home_screen.dart'; 
import 'package:evaluacion_3/screens/login_screen.dart'; 

class AuthGate extends StatelessWidget {
  const AuthGate({super.key});

  @override
  Widget build(BuildContext context) {
    return StreamBuilder<User?>(
      stream: FirebaseAuth.instance.authStateChanges(),
      builder: (context, snapshot) {
        // Si no hay datos (no logueado), muestra Login
        if (!snapshot.hasData) {
          return const LoginScreen();
        }
        // Si hay datos (logueado), muestra Home
        return const HomeScreen();
      },
    );
  }
}
