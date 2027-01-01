package KolejCare_Java;

import java.util.Scanner;
import java.io.*;

public class HostelSystem {
    // ========================================================
    // MIRRAH PART
    private static final int MAX = 100;
    private HostelResident[] residents = new HostelResident[MAX];
    private int residentCount = 0;
    private String fileName = "residents.txt";
    private Scanner sc = new Scanner(System.in);
    // ========================================================

    // ========================================================
    // HARRIS PART
    private int findResidentIndex(String studentID) {
        for (int i = 0; i < residentCount; i++) {
            if (residents[i].getStudentID().equals(studentID)) {
                return i;
            }
        }
        return -1;
    }
    // ========================================================

    public void addResident() {
        if (residentCount >= MAX) {
            System.out.println("\n  [!] Storage full! Maximum limit of " + MAX + " residents reached.");
            return;
        }

        System.out.println("\n+------------------------------------------------------+");
        System.out.println("|                ADD NEW RESIDENT RECORD               |");
        System.out.println("+------------------------------------------------------+");

        // 1. studentID
        String studentID;
        while (true) {
            System.out.printf("  %-22s : ", "Student ID");
            studentID = sc.nextLine().trim();
            if (studentID.isEmpty()) {
                System.out.println("  [!] Student ID cannot be empty. Please try again.");
            } else if (findResidentIndex(studentID) != -1) {
                System.out.println("  [!] Student ID '" + studentID + "' already exists. Enter another ID.");
            } else {
                break;
            }
        }

        // 2. full name
        String name;
        do {
            System.out.printf("  %-22s : ", "Full Name");
            name = sc.nextLine().trim();
            if (name.isEmpty()) {
                System.out.println("  [!] Name cannot be empty. Please try again.");
            }
        } while (name.isEmpty());

        // 3. room number
        String roomNo;
        do {
            System.out.printf("  %-22s : ", "Room No (ex: B-204)");
            roomNo = sc.nextLine().trim();
            if (roomNo.isEmpty()) {
                System.out.println("  [!] Room number cannot be empty. Please try again.");
            }
        } while (roomNo.isEmpty());

        // 4. room capacity
        int roomCapacity;
        while (true) {
            System.out.printf("  %-22s : ", "Room Type [3/4]");
            try {
                roomCapacity = Integer.parseInt(sc.nextLine().trim());
                if (roomCapacity == 3 || roomCapacity == 4) {
                    break;
                }
                System.out.println("  [!] Invalid input! Enter 3 (RM315.00) or 4 (RM210.00).");
            } catch (NumberFormatException e) {
                System.out.println("  [!] Invalid input! Please enter a number (3 or 4).");
            }
        }

        // 5. appliance quantity
        int applianceQty;
        while (true) {
            System.out.printf("  %-22s : ", "Appliance Qty");
            try {
                applianceQty = Integer.parseInt(sc.nextLine().trim());
                if (applianceQty >= 0) {
                    break;
                }
                System.out.println("  [!] Invalid input! Enter 0 or a positive number.");
            } catch (NumberFormatException e) {
                System.out.println("  [!] Invalid input! Please enter a whole number.");
            }
        }

        // 6. appliance type & brand
        String applianceType = "None";
        String applianceBrand = "None";
        if (applianceQty > 0) {
            System.out.printf("  %-22s : ", "Appliance Type");
            applianceType = sc.nextLine().trim();
            if (applianceType.isEmpty())
                applianceType = "N/A";

            System.out.printf("  %-22s : ", "Appliance Brand");
            applianceBrand = sc.nextLine().trim();
            if (applianceBrand.isEmpty())
                applianceBrand = "N/A";
        }

        // 7. subclass object using 7 argument constructor
        HostelResident newResident;
        double baseFee;

        if (roomCapacity == 3) {
            TripleRoomResident triple = new TripleRoomResident(
                    studentID, name, roomNo, roomCapacity, applianceType, applianceBrand, applianceQty);
            baseFee = triple.getBaseRoomFee();
            newResident = triple;
        } else {
            QuadRoomResident quad = new QuadRoomResident(
                    studentID, name, roomNo, roomCapacity, applianceType, applianceBrand, applianceQty);
            baseFee = quad.getBaseRoomFee();
            newResident = quad;
        }

        residents[residentCount] = newResident;
        residentCount++;

        double applianceFee = applianceQty * 10.00;

        System.out.println("\n+------------------------------------------------------+");
        System.out.println("|         [OK] RESIDENT REGISTERED SUCCESSFULLY        |");
        System.out.println("+------------------------------------------------------+");
        System.out.printf("  %-22s : %s%n", "Student ID", newResident.getStudentID());
        System.out.printf("  %-22s : %s%n", "Full Name", newResident.getName());
        System.out.printf("  %-22s : %s (%s)%n", "Room Allocation", newResident.getRoomNo(),
                newResident.getRoomCategory());
        System.out.printf("  %-22s : %s (%s) x %d%n", "Electrical Appliance", newResident.getApplianceType(),
                newResident.getApplianceBrand(), newResident.getApplianceQty());
        System.out.println("  ------------------------------------------------------");
        System.out.printf("  %-22s : RM %7.2f%n", "Base Room Fee", baseFee);
        System.out.printf("  %-22s : RM %7.2f (%d x RM10.00)%n", "Appliance Charge", applianceFee, applianceQty);
        System.out.printf("  %-22s : RM %7.2f%n", "TOTAL SEMESTER FEE", newResident.calculateHostelFee());
        System.out.println("+------------------------------------------------------+");
    }

    // ========================================================
    // HARRIS PART
    // searchResident()
    public void searchResident() {
        String id;

        System.out.print("Enter Student ID to search: ");
        id = sc.nextLine().trim();

        int i = findResidentIndex(id);

        if (i == -1) {
            System.out.println(" [!] Resident not found.");
            return;
        }

        System.out.println(residents[i].toString());
    }

    // updateResident()
    public void updateResident() {
        String id;

        System.out.print("Enter Student ID to update: ");
        id = sc.nextLine().trim();

        int i = findResidentIndex(id);

        if (i == -1) {
            System.out.println(" [!] Resident not found.");
            return;
        }

        System.out.println(" [1] Room Number");
        System.out.println(" [2] Room Type");
        System.out.println(" [3] Appliance Details");
        System.out.print(" Enter choice [1-3] : ");
        String choice = sc.nextLine().trim();

        // updating room no
        if (choice.equals("1")) {
            String room;
            System.out.print("New Room No: ");
            room = sc.nextLine().trim();

            if (room.isEmpty()) {
                System.out.println("  [!] Room number cannot be empty. Please try again.");
                return;
            }
            residents[i].setRoomNo(room);
        }

        // updating room capacity
        else if (choice.equals("2")) {
            int capacity;
            System.out.print("New Room Type [3/4]: ");
            try {
                capacity = Integer.parseInt(sc.nextLine().trim());
            } catch (NumberFormatException e) {
                System.out.println("  [!] Invalid input! Please enter a number (3 or 4).");
                return;
            }

            if (capacity != 3 && capacity != 4) {
                System.out.println("  [!] Invalid input! Enter 3 (RM315.00) or 4 (RM210.00).");
                return;
            }

            HostelResident old = residents[i];
            if (capacity == 3) {
                residents[i] = new TripleRoomResident(old.getStudentID(), old.getName(), old.getRoomNo(), capacity,
                        old.getApplianceType(), old.getApplianceBrand(), old.getApplianceQty());
            } else {
                residents[i] = new QuadRoomResident(old.getStudentID(), old.getName(), old.getRoomNo(), capacity,
                        old.getApplianceType(), old.getApplianceBrand(), old.getApplianceQty());
            }
        }

        // updating appliance details
        else if (choice.equals("3")) {
            int qty;
            System.out.print("New Appliance Qty : ");
            try {
                qty = Integer.parseInt(sc.nextLine().trim());
            } catch (NumberFormatException e) {
                System.out.println("  [!] Invalid input! Please enter a whole number.");
                return;
            }

            if (qty < 0) {
                System.out.println("  [!] Invalid input! Enter 0 or a positive number.");
                return;
            }

            String type = "None";
            String brand = "None";
            if (qty > 0) {
                System.out.print("New Appliance Type: ");
                type = sc.nextLine().trim();
                if (type.isEmpty())
                    type = "N/A";

                System.out.print("New Appliance Brand: ");
                brand = sc.nextLine().trim();
                if (brand.isEmpty())
                    brand = "N/A";
            }

            residents[i].setApplianceType(type);
            residents[i].setApplianceBrand(brand);
            residents[i].setApplianceQty(qty);
        }

        else {
            System.out.println(" [!] Invalid choice.");
            return;
        }

        System.out.printf(" [OK] Record Updated. New Total Fee : RM %.2f%n", residents[i].calculateHostelFee());
    }
    // ========================================================

    // ========================================================
    // MIRRAH PART
    // generateReport(), saveToFile(), loadFromFile(), main(String[] args)
    // ========================================================
    public void generateReport() {
        if (residentCount == 0) {
            System.out.println("\n  [!] No resident records found. Add residents first to generate report.");
            return;
        }

        int tripleCount = 0;
        int quadCount = 0;
        int totalAppliances = 0;
        double totalRevenue = 0.0;

        System.out.println(
                "\n+----------------------------------------------------------------------------------------------+");
        System.out.println(
                "|                              KOLEJCARE COLLEGE SUMMARY REPORT                                |");
        System.out.println(
                "+----------------------------------------------------------------------------------------------+");
        System.out.printf("| %-12s | %-20s | %-8s | %-6s | %-15s | %-3s | %-10s |%n",
                "Student ID", "Full Name", "Room No", "Type", "Appliance", "Qty", "Total Fee");
        System.out.println(
                "+----------------------------------------------------------------------------------------------+");

        for (int i = 0; i < residentCount; i++) {
            HostelResident r = residents[i];
            if (r.getRoomCapacity() == 3) {
                tripleCount++;
            } else if (r.getRoomCapacity() == 4) {
                quadCount++;
            }
            totalAppliances += r.getApplianceQty();
            totalRevenue += r.calculateHostelFee();

            System.out.printf("| %-12s | %-20.20s | %-8s | %d-Pax  | %-15.15s | %-3d | RM %7.2f |%n",
                    r.getStudentID(),
                    r.getName(),
                    r.getRoomNo(),
                    r.getRoomCapacity(),
                    r.getApplianceType(),
                    r.getApplianceQty(),
                    r.calculateHostelFee());
        }

        System.out.println(
                "+----------------------------------------------------------------------------------------------+");
        System.out.printf("  Total Residents             : %d%n", residentCount);
        System.out.printf("  Triple Room Residents (315) : %d%n", tripleCount);
        System.out.printf("  Quad Room Residents (210)   : %d%n", quadCount);
        System.out.printf("  Total Appliances            : %d%n", totalAppliances);
        System.out.printf("  Total Revenue               : RM %.2f%n", totalRevenue);
        System.out.println(
                "+----------------------------------------------------------------------------------------------+");

    }

    public void saveToFile() {
        try (PrintWriter writer = new PrintWriter(new FileWriter(fileName))) {
            for (int i = 0; i < residentCount; i++) {
                HostelResident r = residents[i];
                writer.printf("%s|%s|%s|%d|%s|%s|%d|%.2f%n",
                        r.getStudentID(),
                        r.getName(),
                        r.getRoomNo(),
                        r.getRoomCapacity(),
                        r.getApplianceType(),
                        r.getApplianceBrand(),
                        r.getApplianceQty(),
                        r.calculateHostelFee());
            }
            System.out
                    .println("\n  [OK] " + residentCount + " resident records saved to " + fileName + " successfully.");
        } catch (IOException e) {
            System.out.println("\n  [!] Error saving to file: " + e.getMessage());
        }
    }

    public void loadFromFile() {
        File file = new File(fileName);
        if (!file.exists()) {
            System.out.println("\n  [!] No existing " + fileName + " resident records found. Starting fresh.");
            return;
        }

        residentCount = 0; // Reset count before loading
        try (BufferedReader reader = new BufferedReader(new FileReader(file))) {
            String line;
            while ((line = reader.readLine()) != null && residentCount < MAX) {
                line = line.trim();
                if (line.isEmpty())
                    continue; // Skip empty lines

                String[] parts = line.split("\\|");
                if (parts.length == 8) {
                    String id = parts[0];
                    String name = parts[1];
                    String roomNo = parts[2];
                    int capacity = Integer.parseInt(parts[3]);
                    String appType = parts[4];
                    String appBrand = parts[5];
                    int appQty = Integer.parseInt(parts[6]);

                    if (capacity == 3) {
                        residents[residentCount] = new TripleRoomResident(id, name, roomNo, capacity, appType, appBrand,
                                appQty);
                        residentCount++;
                    } else if (capacity == 4) {
                        residents[residentCount] = new QuadRoomResident(id, name, roomNo, capacity, appType, appBrand,
                                appQty);
                        residentCount++;
                    }
                }
            }
            System.out.println("\n  [OK] Loaded " + residentCount + " resident record(s) from " + fileName + ".");
        } catch (IOException | NumberFormatException e) {
            System.out.println("\n  [!] Error loading from file: " + e.getMessage());
        }
    }

    public static void main(String[] args) {
        HostelSystem system = new HostelSystem();
        system.loadFromFile(); // Mirrah's function: auto-load residents.txt

        int choice = 0;
        do {
            System.out.println("\n===========================================================");
            System.out.println("       KOLEJCARE: RESIDENTIAL COLLEGE SYSTEM (JAVA)        ");
            System.out.println("===========================================================");
            System.out.println("  [1] Add New Resident");
            System.out.println("  [2] Search Resident by Student ID");
            System.out.println("  [3] Update Resident Record");
            System.out.println("  [4] Delete Resident Record");
            System.out.println("  [5] Generate College Summary Report");
            System.out.println("  [6] Save & Exit");
            System.out.println("===========================================================");
            System.out.print("  Enter your choice [1-6]: ");

            try {
                choice = Integer.parseInt(system.sc.nextLine().trim());
            } catch (NumberFormatException e) {
                System.out.println("\n  [!] Invalid input! Please enter a number between 1 and 6.");
                continue;
            }

            switch (choice) {
                case 1:
                    system.addResident();
                    break;
                case 2:
                    system.searchResident();
                    break;
                case 3:
                    system.updateResident();
                    break;
                case 4:
                    // system.deleteResident(); // Uncomment once Harris pushes deleteResident()
                    System.out.println("\n  [!] Delete feature not added yet.");
                    break;
                case 5:
                    system.generateReport();
                    break;
                case 6:
                    system.saveToFile();
                    System.out.println("\n  Thank you for using KolejCare. Goodbye!\n");
                    break;
                default:
                    System.out.println("\n  [!] Invalid choice. Please enter a number between 1 and 6.");
            }
        } while (choice != 6);
    } // closes main()
} // closes HostelSystem class
