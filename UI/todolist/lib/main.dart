// import 'package:flutter/material.dart';
// import 'package:firebase_core/firebase_core.dart';
// import 'package:firebase_database/firebase_database.dart';

// // variable to setup colors
// const Color primaryColor = Color.fromARGB(255, 61, 194, 236);


// void main() async {
//   WidgetsFlutterBinding.ensureInitialized();
//   await Firebase.initializeApp();
//   runApp(const MyApp());
// }

// class MyApp extends StatelessWidget {
//   const MyApp({super.key});

//   @override
//   Widget build(BuildContext context) {
//     return MaterialApp(
//       debugShowCheckedModeBanner: false,
//       title: 'Smart Calendar',
//       theme: ThemeData(
//         brightness: Brightness.light,
//         primarySwatch: Colors.teal,
//         scaffoldBackgroundColor: const Color(0xFFF7F8FA),
//         inputDecorationTheme: InputDecorationTheme(
//           filled: true,
//           fillColor: Colors.white,
//           contentPadding: const EdgeInsets.symmetric(vertical: 14, horizontal: 16),
//           border: OutlineInputBorder(
//             borderRadius: BorderRadius.circular(14),
//             borderSide: BorderSide.none,
//           ),
//         ),
//         cardTheme: CardTheme(
//           color: Colors.white,
//           shape: RoundedRectangleBorder(
//             borderRadius: BorderRadius.circular(16),
//           ),
//           elevation: 3,
//         ),
//       ),
//       home: const TaskPage(),
//     );
//   }
// }

// class TaskPage extends StatefulWidget {
//   const TaskPage({super.key});

//   @override
//   State<TaskPage> createState() => _TaskPageState();
// }

// class _TaskPageState extends State<TaskPage> {
//   final TextEditingController _taskController = TextEditingController();
//   final TextEditingController _dateController = TextEditingController();
//   final TextEditingController _timeController = TextEditingController();

//   final DatabaseReference _dbRef = FirebaseDatabase.instance.ref("tasks");

//   Future<void> _addTask() async {
//     if (_taskController.text.isEmpty) return;

//     await _dbRef.push().set({
//       "title": _taskController.text,
//       "date": _dateController.text,
//       "time": _timeController.text,
//       "timestamp": ServerValue.timestamp,
//     });

//     _taskController.clear();
//     _dateController.clear();
//     _timeController.clear();
//   }

//   Future<void> _pickDate() async {
//     DateTime? picked = await showDatePicker(
//       context: context,
//       initialDate: DateTime.now(),
//       firstDate: DateTime(2020),
//       lastDate: DateTime(2100),
//     );
//     if (picked != null) {
//       setState(() {
//         _dateController.text =
//             "${picked.day.toString().padLeft(2, '0')}/${picked.month.toString().padLeft(2, '0')}/${picked.year}";
//       });
//     }
//   }

//   Future<void> _pickTime() async {
//     TimeOfDay? picked = await showTimePicker(
//       context: context,
//       initialTime: TimeOfDay.now(),
//     );
//     if (picked != null) {
//       setState(() {
//         _timeController.text =
//             "${picked.hour.toString().padLeft(2, '0')}:${picked.minute.toString().padLeft(2, '0')}";
//       });
//     }
//   }

//   @override
//   Widget build(BuildContext context) {
//     return Scaffold(
//       appBar: AppBar(
//         title: const Text(
//           "SMART CALENDAR",

//           style: TextStyle(
//             color: Colors.white,
//             fontWeight: FontWeight.w600,
//             fontSize: 22,
//           ), 
//         ), 
//         elevation: 0,
//         backgroundColor: primaryColor,
//         centerTitle: true,
//       ),
//       body: Column(
//         children: [
//           // Form nhập task
//           Container(
//             color: Colors.teal.shade50,
//             padding: const EdgeInsets.all(16),
//             child: Column(
//               children: [
//                 TextField(
//                   controller: _taskController,
//                   decoration: const InputDecoration(
//                     labelText: "Task",
//                     prefixIcon: Icon(Icons.task_alt),
//                   ),
//                 ),
//                 const SizedBox(height: 12),
//                 Row(
//                   children: [
//                     Expanded(
//                       child: TextField(
//                         controller: _dateController,
//                         readOnly: true,
//                         onTap: _pickDate,
//                         decoration: const InputDecoration(
//                           labelText: "Date",
//                           prefixIcon: Icon(Icons.calendar_today),
//                         ),
//                       ),
//                     ),
//                     const SizedBox(width: 12),
//                     Expanded(
//                       child: TextField(
//                         controller: _timeController,
//                         readOnly: true,
//                         onTap: _pickTime,
//                         decoration: const InputDecoration(
//                           hintText: "Time",
//                           prefixIcon: Icon(Icons.access_time),
//                         ),
//                       ),
//                     ),
//                   ],
//                 ),
//                 const SizedBox(height: 16),
//                 SizedBox(
//                   width: double.infinity,
//                   child: ElevatedButton.icon(
//                     onPressed: _addTask,
//                     icon: const Icon(Icons.add, color: Colors.white,),
//                     label: const Text("Add Task"),
//                     style: ElevatedButton.styleFrom(
//                       padding: const EdgeInsets.symmetric(vertical: 14),
//                       shape: RoundedRectangleBorder(
//                         borderRadius: BorderRadius.circular(12),
//                       ),
//                       backgroundColor: primaryColor,
//                       foregroundColor: Colors.white,
//                     ),
//                   ),
//                 ),
//               ],
//             ),
//           ),

//           // Danh sách task
//           Expanded(
//             child: StreamBuilder(
//               stream: _dbRef.onValue,
//               builder: (context, snapshot) {
//                 if (snapshot.hasError) {
//                   return const Center(child: Text("❌ Error loading tasks"));
//                 }
//                 if (!snapshot.hasData || snapshot.data?.snapshot.value == null) {
//                   return const Center(child: Text("✨ No tasks yet"));
//                 }

//                 final data = (snapshot.data!.snapshot.value as Map).entries.toList();

//                 return ListView.builder(
//                   padding: const EdgeInsets.all(12),
//                   itemCount: data.length,
//                   itemBuilder: (context, index) {
//                     final taskKey = data[index].key;
//                     final task = data[index].value as Map;

//                     return Dismissible(
//                       key: Key(taskKey),
//                       direction: DismissDirection.horizontal,
//                       onDismissed: (_) {
//                         _dbRef.child(taskKey).remove();
//                         ScaffoldMessenger.of(context).showSnackBar(
//                           SnackBar(content: Text("Task '${task["title"]}' deleted")),
//                         );
//                       },
//                       background: Container(
//                         alignment: Alignment.centerLeft,
//                         padding: const EdgeInsets.only(left: 20),
//                         color: Colors.red,
//                         child: const Icon(Icons.delete, color: Colors.white),
//                       ),
//                       secondaryBackground: Container(
//                         alignment: Alignment.centerRight,
//                         padding: const EdgeInsets.only(right: 20),
//                         color: Colors.red,
//                         child: const Icon(Icons.delete, color: Colors.white),
//                       ),
//                       child: Card(
//                         margin: const EdgeInsets.symmetric(vertical: 8),
//                         child: ListTile(
//                           leading: const Icon(Icons.check_circle_outline, color: primaryColor),
//                           title: Text(task["title"] ?? "",
//                               style: const TextStyle(fontWeight: FontWeight.w600)),
//                           subtitle: Text("${task["date"]} • ${task["time"]}"),
//                         ),
//                       ),
//                     );
//                   },
//                 );
//               },
//             ),
//           ),
//         ],
//       ),
//     );
//   }
// }



import 'package:flutter/material.dart';
import 'package:firebase_core/firebase_core.dart';
import 'package:firebase_database/firebase_database.dart';

// variable to setup colors
const Color primaryColor = Color.fromARGB(255, 61, 194, 236);


void main() async {
  WidgetsFlutterBinding.ensureInitialized();
  await Firebase.initializeApp();
  runApp(const MyApp());
}

class MyApp extends StatelessWidget {
  const MyApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      debugShowCheckedModeBanner: false,
      title: 'Smart Calendar',
      theme: ThemeData(
        brightness: Brightness.light,
        primarySwatch: Colors.teal,
        scaffoldBackgroundColor: const Color(0xFFF7F8FA),
        inputDecorationTheme: InputDecorationTheme(
          filled: true,
          fillColor: Colors.white,
          contentPadding: const EdgeInsets.symmetric(vertical: 14, horizontal: 16),
          border: OutlineInputBorder(
            borderRadius: BorderRadius.circular(14),
            borderSide: BorderSide.none,
          ),
        ),
        cardTheme: CardTheme(
          color: Colors.white,
          shape: RoundedRectangleBorder(
            borderRadius: BorderRadius.circular(16),
          ),
          elevation: 3,
        ),
      ),
      home: const TaskPage(),
    );
  }
}

class TaskPage extends StatefulWidget {
  const TaskPage({super.key});

  @override
  State<TaskPage> createState() => _TaskPageState();
}

class _TaskPageState extends State<TaskPage> {
  final TextEditingController _taskController = TextEditingController();
  final TextEditingController _dateController = TextEditingController();
  final TextEditingController _timeController = TextEditingController();

  final DatabaseReference _dbRef = FirebaseDatabase.instance.ref("tasks");

  Future<void> _addTask() async {
    if (_taskController.text.isEmpty) return;

    await _dbRef.push().set({
      "title": _taskController.text,
      "date": _dateController.text,
      "time": _timeController.text,
      "timestamp": ServerValue.timestamp,
    });

    _taskController.clear();
    _dateController.clear();
    _timeController.clear();
  }

  
  Future<void> _showEditTaskDialog(String taskKey, Map task) async {
  final formKey = GlobalKey<FormState>();
  final TextEditingController titleCtrl =
      TextEditingController(text: task["title"] ?? "");
  final TextEditingController dateCtrl =
      TextEditingController(text: task["date"] ?? "");
  final TextEditingController timeCtrl =
      TextEditingController(text: task["time"] ?? "");

  await showDialog(
    context: context,
    barrierDismissible: true,
    builder: (context) {
      return Dialog(

        shape: RoundedRectangleBorder(borderRadius: BorderRadius.circular(20)),
        child: Padding(
          padding: const EdgeInsets.all(20),
          child: Form(
            key: formKey,
            child: Column(
              mainAxisSize: MainAxisSize.min,
              children: [
                // Header
                Row(
                  children: [
                    Icon(Icons.edit, color: primaryColor),
                    const SizedBox(width: 8),
                    Text(
                      "Chỉnh sửa task",
                      style: TextStyle(
                        fontSize: 18,
                        fontWeight: FontWeight.bold,
                        color: primaryColor,
                      ),
                    ),
                    const Spacer(),
                    IconButton(
                      onPressed: () => Navigator.pop(context),
                      icon: const Icon(Icons.close),
                    ),
                  ],
                ),
                const SizedBox(height: 12),

                // Title
                TextFormField(
                  controller: titleCtrl,
                  decoration: InputDecoration(
                    labelText: "Tiêu đề",
                    prefixIcon: Icon(Icons.task_alt, color: primaryColor),
                    border: OutlineInputBorder(
                      borderRadius: BorderRadius.circular(12),
                    ),
                  ),
                  validator: (v) =>
                      (v == null || v.trim().isEmpty) ? "Nhập tiêu đề" : null,
                ),
                const SizedBox(height: 12),

                // Date & Time
                Row(
                  children: [
                    Expanded(
                      child: TextFormField(
                        controller: dateCtrl,
                        readOnly: true,
                        decoration: InputDecoration(
                          labelText: "Ngày",
                          prefixIcon: Icon(Icons.calendar_today,
                              color: primaryColor),
                          border: OutlineInputBorder(
                            borderRadius: BorderRadius.circular(12),
                          ),
                        ),
                        onTap: () async {
                          final now = DateTime.now();
                          final safe =
                              DateTime.tryParse(dateCtrl.text) ?? now;
                          final picked = await showDatePicker(
                            context: context,
                            initialDate: safe,
                            firstDate: DateTime(2020),
                            lastDate: DateTime(2100),
                          );
                          if (picked != null) {
                            dateCtrl.text =
                                "${picked.day.toString().padLeft(2, '0')}/${picked.month.toString().padLeft(2, '0')}/${picked.year}";
                          }
                        },
                      ),
                    ),
                    const SizedBox(width: 12),
                    Expanded(
                      child: TextFormField(
                        controller: timeCtrl,
                        readOnly: true,
                        decoration: InputDecoration(
                          labelText: "Giờ",
                          prefixIcon: Icon(Icons.access_time,
                              color: primaryColor),
                          border: OutlineInputBorder(
                            borderRadius: BorderRadius.circular(12),
                          ),
                        ),
                        onTap: () async {
                          final now = TimeOfDay.now();
                          final picked = await showTimePicker(
                            context: context,
                            initialTime: now,
                          );
                          if (picked != null) {
                            timeCtrl.text = picked.format(context);
                          }
                        },
                      ),
                    ),
                  ],
                ),
                const SizedBox(height: 20),

                // Buttons
                Row(
                  children: [
                    Expanded(
                      child: OutlinedButton.icon(
                        style: OutlinedButton.styleFrom(
                          foregroundColor: primaryColor,
                          side: BorderSide(color: primaryColor),
                          shape: RoundedRectangleBorder(
                            borderRadius: BorderRadius.circular(12),
                          ),
                        ),
                        icon: const Icon(Icons.undo),
                        label: const Text("Khôi phục"),
                        onPressed: () {
                          titleCtrl.text = task["title"] ?? "";
                          dateCtrl.text = task["date"] ?? "";
                          timeCtrl.text = task["time"] ?? "";
                        },
                      ),
                    ),
                    const SizedBox(width: 12),
                    Expanded(
                      child: ElevatedButton.icon(
                        style: ElevatedButton.styleFrom(
                          backgroundColor: primaryColor,
                          foregroundColor: Colors.white,
                          shape: RoundedRectangleBorder(
                            borderRadius: BorderRadius.circular(12),
                          ),
                        ),
                        icon: const Icon(Icons.save),
                        label: const Text("Lưu"),
                        onPressed: () async {
                          if (!formKey.currentState!.validate()) return;
                          await _dbRef.child(taskKey).update({
                            "title": titleCtrl.text.trim(),
                            "date": dateCtrl.text.trim(),
                            "time": timeCtrl.text.trim(),
                            "updatedAt": ServerValue.timestamp,
                          });
                          if (context.mounted) Navigator.pop(context);
                          ScaffoldMessenger.of(context).showSnackBar(
                            const SnackBar(content: Text("✅ Đã cập nhật task")),
                          );
                        },
                      ),
                    ),
                  ],
                ),
              ],
            ),
          ),
        ),
      );
    },
  );
}



Future<void> _pickDate() async {
    DateTime? picked = await showDatePicker(
      context: context,
      initialDate: DateTime.now(),
      firstDate: DateTime(2020),
      lastDate: DateTime(2100),
    );
    if (picked != null) {
      setState(() {
        _dateController.text =
            "${picked.day.toString().padLeft(2, '0')}/${picked.month.toString().padLeft(2, '0')}/${picked.year}";
      });
    }
  }

  Future<void> _pickTime() async {
    TimeOfDay? picked = await showTimePicker(
      context: context,
      initialTime: TimeOfDay.now(),
    );
    if (picked != null) {
      setState(() {
        _timeController.text =
            "${picked.hour.toString().padLeft(2, '0')}:${picked.minute.toString().padLeft(2, '0')}";
      });
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: const Text(
          "SMART CALENDAR",

          style: TextStyle(
            color: Colors.white,
            fontWeight: FontWeight.w600,
            fontSize: 22,
          ), 
        ), 
        elevation: 0,
        backgroundColor: primaryColor,
        centerTitle: true,
      ),
      body: Column(
        children: [
          // Form nhập task
          Container(
            color: Colors.teal.shade50,
            padding: const EdgeInsets.all(16),
            child: Column(
              children: [
                TextField(
                  controller: _taskController,
                  decoration: const InputDecoration(
                    labelText: "Task",
                    prefixIcon: Icon(Icons.task_alt),
                  ),
                ),
                const SizedBox(height: 12),
                Row(
                  children: [
                    Expanded(
                      child: TextField(
                        controller: _dateController,
                        readOnly: true,
                        onTap: _pickDate,
                        decoration: const InputDecoration(
                          labelText: "Date",
                          prefixIcon: Icon(Icons.calendar_today),
                        ),
                      ),
                    ),
                    const SizedBox(width: 12),
                    Expanded(
                      child: TextField(
                        controller: _timeController,
                        readOnly: true,
                        onTap: _pickTime,
                        decoration: const InputDecoration(
                          hintText: "Time",
                          prefixIcon: Icon(Icons.access_time),
                        ),
                      ),
                    ),
                  ],
                ),
                const SizedBox(height: 16),
                SizedBox(
                  width: double.infinity,
                  child: ElevatedButton.icon(
                    onPressed: _addTask,
                    icon: const Icon(Icons.add, color: Colors.white,),
                    label: const Text("Add Task"),
                    style: ElevatedButton.styleFrom(
                      padding: const EdgeInsets.symmetric(vertical: 14),
                      shape: RoundedRectangleBorder(
                        borderRadius: BorderRadius.circular(12),
                      ),
                      backgroundColor: primaryColor,
                      foregroundColor: Colors.white,
                    ),
                  ),
                ),
              ],
            ),
          ),

          // Danh sách task
          Expanded(
            child: StreamBuilder(
              stream: _dbRef.onValue,
              builder: (context, snapshot) {
                if (snapshot.hasError) {
                  return const Center(child: Text("❌ Error loading tasks"));
                }
                if (!snapshot.hasData || snapshot.data?.snapshot.value == null) {
                  return const Center(child: Text("✨ No tasks yet"));
                }

                final data = (snapshot.data!.snapshot.value as Map).entries.toList();

                return ListView.builder(
                  padding: const EdgeInsets.all(12),
                  itemCount: data.length,
                  itemBuilder: (context, index) {
                    final taskKey = data[index].key;
                    final task = data[index].value as Map;

                    return Dismissible(
                      key: Key(taskKey),
                      direction: DismissDirection.horizontal,
                      onDismissed: (_) {
                        _dbRef.child(taskKey).remove();
                        ScaffoldMessenger.of(context).showSnackBar(
                          SnackBar(content: Text("Task '${task["title"]}' deleted")),
                        );
                      },
                      background: Container(
                        alignment: Alignment.centerLeft,
                        padding: const EdgeInsets.only(left: 20),
                        color: Colors.red,
                        child: const Icon(Icons.delete, color: Colors.white),
                      ),
                      secondaryBackground: Container(
                        alignment: Alignment.centerRight,
                        padding: const EdgeInsets.only(right: 20),
                        color: Colors.red,
                        child: const Icon(Icons.delete, color: Colors.white),
                      ),
                      child: Card(
                        margin: const EdgeInsets.symmetric(vertical: 8),
                        child: ListTile(
                          onTap: () => _showEditTaskDialog(taskKey, task),
                          leading: const Icon(Icons.check_circle_outline, color: primaryColor),
                          title: Text(task["title"] ?? "",
                              style: const TextStyle(fontWeight: FontWeight.w600)),
                          subtitle: Text("${task["date"]} • ${task["time"]}"),
                        ),
                      ),
                    );
                  },
                );
              },
            ),
          ),
        ],
      ),
    );
  }
}
