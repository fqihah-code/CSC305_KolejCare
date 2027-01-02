package KolejCare_Java;

import java.util.Scanner;
import java.io.*;

public class HostelSystem {
    // Terminal colours
    private static final String RED = "\u001B[1;31m";
    private static final String GREEN = "\u001B[1;32m";
    private static final String RESET = "\u001B[0m";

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

    // Room No & Capacity Safeguard
    // Reads one line of input; '|' separates fields in residents.txt, so it is not allowed
    private String readText() {
        String text = sc.nextLine().trim();
        if (text.contains("|")) {
            text = text.replace('|', '/');
            System.out.println("\n" + RED + "  [!] The '|' symbol is not allowed, changed to '/'." + RESET + "\n");
        }
        return text;
    }

    // Accepts a block letter + 3 digits and returns it as e.g. A100 (null if invalid)
    private String formatRoomNo(String room) {
        String clean = room.replace("-", "").replace(" ", "").toUpperCase();
        return clean.matches("[A-Z][0-9]{3}") ? clean : null;
    }

    // Checks room type and space; skipIndex = resident being updated (-1 for new)
    private boolean canJoinRoom(String roomNo, int capacity, int skipIndex) {
        int count = 0;
        for (int i = 0; i < residentCount; i++) {
            if (i != skipIndex && residents[i].getRoomNo().equals(roomNo)) {
                if (residents[i].getRoomCapacity() != capacity) {
                    System.out.println("\n" + RED + "  [!] Room " + roomNo + " is a " + residents[i].getRoomCapacity() + "-person room." + RESET + "\n");
                    return false;
                }
                count++;
            }
        }
        if (count >= capacity) {
            System.out.println("\n" + RED + "  [!] Room " + roomNo + " is already full (" + count + "/" + capacity + ")." + RESET + "\n");
            return false;
        }
        return true;
    }
    // ========================================================

    public void addResident() {
        if (residentCount >= MAX) {
            System.out.println("\n" + RED + "  [!] Storage full! Maximum limit of " + MAX + " residents reached." + RESET + "\n");
            return;
        }

        System.out.println("\n+------------------------------------------------------+");
        System.out.println("|                ADD NEW RESIDENT RECORD               |");
        System.out.println("+------------------------------------------------------+");

        // 1. studentID
        String studentID;
        while (true) {
            System.out.printf("  %-22s : ", "Student ID");
            studentID = readText();
            if (studentID.isEmpty()) {
                System.out.println("\n" + RED + "  [!] Student ID cannot be empty. Please try again." + RESET + "\n");
            } else if (findResidentIndex(studentID) != -1) {
                System.out.println("\n" + RED + "  [!] Student ID '" + studentID + "' already exists. Enter another ID." + RESET + "\n");
            } else {
                break;
            }
        }

        // 2. full name
        String name;
        do {
            System.out.printf("  %-22s : ", "Full Name");
            name = readText();
            if (name.isEmpty()) {
                System.out.println("\n" + RED + "  [!] Name cannot be empty. Please try again." + RESET + "\n");
            }
        } while (name.isEmpty());

        // Redo/Loop Room Number and Room Type
        String roomNo;
        int roomCapacity;
        do {
            // 3. room number
            do {
                System.out.printf("  %-22s : ", "Room No (ex: A100)");
                roomNo = formatRoomNo(sc.nextLine().trim());
                if (roomNo == null) {
                    System.out.println("\n" + RED + "  [!] Use a block letter and 3 digits, e.g. A100." + RESET + "\n");
                }
            } while (roomNo == null);

            // 4. room capacity
            while (true) {
                System.out.printf("  %-22s : ", "Room Type [3/4]");
                try {
                    roomCapacity = Integer.parseInt(sc.nextLine().trim());
                    if (roomCapacity == 3 || roomCapacity == 4) {
                        break;
                    }
                    System.out.println("\n" + RED + "  [!] Invalid input! Enter 3 (RM315.00) or 4 (RM210.00)." + RESET + "\n");
                } catch (NumberFormatException e) {
                    System.out.println("\n" + RED + "  [!] Invalid input! Please enter a number (3 or 4)." + RESET + "\n");
                }
            }
        } while (!canJoinRoom(roomNo, roomCapacity, -1));

        // 5. appliance quantity
        int applianceQty;
        while (true) {
            System.out.printf("  %-22s : ", "Appliance Qty");
            try {
                applianceQty = Integer.parseInt(sc.nextLine().trim());
                if (applianceQty >= 0) {
                    break;
                }
                System.out.println("\n" + RED + "  [!] Invalid input! Enter 0 or a positive number." + RESET + "\n");
            } catch (NumberFormatException e) {
                System.out.println("\n" + RED + "  [!] Invalid input! Please enter a whole number." + RESET + "\n");
            }
        }

        // 6. appliance type & brand (loops once per appliance)
        String applianceType = "None";
        String applianceBrand = "None";
        if (applianceQty > 0) {
            StringBuilder typeBuilder = new StringBuilder();
            StringBuilder brandBuilder = new StringBuilder();

            for (int a = 0; a < applianceQty; a++) {
                System.out.println("\n  --- Appliance " + (a + 1) + " of " + applianceQty + " ---");

                System.out.printf("  %-22s : ", "Appliance Type");
                String tempType = readText();
                if (tempType.isEmpty())
                    tempType = "N/A";

                System.out.printf("  %-22s : ", "Appliance Brand");
                String tempBrand = readText();
                if (tempBrand.isEmpty())
                    tempBrand = "N/A";

                if (a > 0) {
                    typeBuilder.append(", ");
                    brandBuilder.append(", ");
                }
                typeBuilder.append(tempType);
                brandBuilder.append(tempBrand);
            }
            applianceType = typeBuilder.toString();
            applianceBrand = brandBuilder.toString();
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
        System.out.println(GREEN + "|         [OK] RESIDENT REGISTERED SUCCESSFULLY        |" + RESET);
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

        System.out.print("\n  Enter Student ID to search: ");
        id = sc.nextLine().trim();

        int i = findResidentIndex(id);

        if (i == -1) {
            System.out.println("\n" + RED + "  [!] Resident not found." + RESET);
            return;
        }

        System.out.println("\n" + residents[i].toString());
    }

    // updateResident()
    public void updateResident() {
        String id;

        System.out.print("\n  Enter Student ID to update: ");
        id = sc.nextLine().trim();

        int i = findResidentIndex(id);

        if (i == -1) {
            System.out.println("\n" + RED + "  [!] Resident not found." + RESET);
            return;
        }

        System.out.println("\n  [1] Room Number");
        System.out.println("  [2] Room Type");
        System.out.println("  [3] Appliance Details");
        System.out.print("  Enter choice [1-3] : ");
        String choice = sc.nextLine().trim();

        // updating room no
        if (choice.equals("1")) {
            String room;
            System.out.print("\n  New Room No: ");
            room = formatRoomNo(sc.nextLine().trim());

            // Check room number format
            if (room == null) {
                System.out.println("\n" + RED + "  [!] Use a block letter and 3 digits, e.g. A100." + RESET);
                return;
            }
            // Check room type & space in the new room
            if (!canJoinRoom(room, residents[i].getRoomCapacity(), i))
                return;
            residents[i].setRoomNo(room);
        }

        // updating room capacity
        else if (choice.equals("2")) {
            int capacity;
            System.out.print("\n  New Room Type [3/4]: ");
            try {
                capacity = Integer.parseInt(sc.nextLine().trim());
            } catch (NumberFormatException e) {
                System.out.println("\n" + RED + "  [!] Invalid input! Please enter a number (3 or 4)." + RESET);
                return;
            }

            if (capacity != 3 && capacity != 4) {
                System.out.println("\n" + RED + "  [!] Invalid input! Enter 3 (RM315.00) or 4 (RM210.00)." + RESET);
                return;
            }

            // Check roommates' room type & available space
            if (!canJoinRoom(residents[i].getRoomNo(), capacity, i))
                return;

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
            System.out.print("\n  New Appliance Qty : ");
            try {
                qty = Integer.parseInt(sc.nextLine().trim());
            } catch (NumberFormatException e) {
                System.out.println("\n" + RED + "  [!] Invalid input! Please enter a whole number." + RESET);
                return;
            }

            if (qty < 0) {
                System.out.println("\n" + RED + "  [!] Invalid input! Enter 0 or a positive number." + RESET);
                return;
            }

            String type = "None";
            String brand = "None";
            if (qty > 0) {
                StringBuilder typeBuilder = new StringBuilder();
                StringBuilder brandBuilder = new StringBuilder();

                for (int a = 0; a < qty; a++) {
                    System.out.println("\n  --- Appliance " + (a + 1) + " of " + qty + " ---");

                    System.out.print("  New Appliance Type  : ");
                    String tempType = readText();
                    if (tempType.isEmpty())
                        tempType = "N/A";

                    System.out.print("  New Appliance Brand : ");
                    String tempBrand = readText();
                    if (tempBrand.isEmpty())
                        tempBrand = "N/A";

                    if (a > 0) {
                        typeBuilder.append(", ");
                        brandBuilder.append(", ");
                    }
                    typeBuilder.append(tempType);
                    brandBuilder.append(tempBrand);
                }
                type = typeBuilder.toString();
                brand = brandBuilder.toString();
            }

            residents[i].setApplianceType(type);
            residents[i].setApplianceBrand(brand);
            residents[i].setApplianceQty(qty);
        }

        else {
            System.out.println("\n" + RED + "  [!] Invalid choice." + RESET);
            return;
        }

        System.out.printf("\n" + GREEN + "  [OK] Record Updated. New Total Fee : RM %.2f" + RESET + "%n", residents[i].calculateHostelFee());
    }

    // deleteResident()
    public void deleteResident() {
        System.out.print("\n  Enter Student ID to delete: ");
        String id = sc.nextLine().trim();

        int i = findResidentIndex(id);
        if (i == -1) {
            System.out.println("\n" + RED + "  [!] Resident not found." + RESET);
            return;
        }

        System.out.print("\n  Delete " + residents[i].getName() + " (" + residents[i].getStudentID() + ")? [Y/N] : ");
        String confirm = sc.nextLine().trim();

        if (!confirm.equalsIgnoreCase("Y")) {
            System.out.println("\n  Delete cancelled.");
            return;
        }

        for (int j = i; j < residentCount - 1; j++) {
            residents[j] = residents[j + 1];
        }
        residents[residentCount - 1] = null;
        residentCount--;

        System.out.println("\n" + GREEN + "  [OK] Resident deleted." + RESET);
    }
    // ========================================================

    // ========================================================
    // MIRRAH PART
    // generateReport(), saveToFile(), loadFromFile(), main(String[] args)
    // ========================================================
    public void generateReport() {
        if (residentCount == 0) {
            System.out.println("\n" + RED + "  [!] No resident records found. Add residents first to generate report." + RESET);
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

        System.out.print("\nSave this report to report.txt? (Y/N): ");
        String saveChoice = sc.nextLine().trim();

        if (saveChoice.equalsIgnoreCase("Y")) {
            try (PrintWriter txt = new PrintWriter(new FileWriter("report.txt"))) {
                txt.println(
                        "+----------------------------------------------------------------------------------------------+");
                txt.println(
                        "|                              KOLEJCARE COLLEGE SUMMARY REPORT                                |");
                txt.println(
                        "+----------------------------------------------------------------------------------------------+");
                txt.printf("| %-12s | %-20s | %-8s | %-6s | %-15s | %-3s | %-10s |%n",
                        "Student ID", "Full Name", "Room No", "Type", "Appliance", "Qty", "Total Fee");
                txt.println(
                        "+----------------------------------------------------------------------------------------------+");

                for (int i = 0; i < residentCount; i++) {
                    HostelResident r = residents[i];
                    txt.printf("| %-12s | %-20.20s | %-8s | %d-Pax  | %-15.15s | %-3d | RM %7.2f |%n",
                            r.getStudentID(),
                            r.getName(),
                            r.getRoomNo(),
                            r.getRoomCapacity(),
                            r.getApplianceType(),
                            r.getApplianceQty(),
                            r.calculateHostelFee());
                }

                txt.println(
                        "+----------------------------------------------------------------------------------------------+");
                txt.printf("  Total Residents             : %d%n", residentCount);
                txt.printf("  Triple Room Residents (315) : %d%n", tripleCount);
                txt.printf("  Quad Room Residents (210)   : %d%n", quadCount);
                txt.printf("  Total Appliances            : %d%n", totalAppliances);
                txt.printf("  Total Revenue               : RM %.2f%n", totalRevenue);
                txt.println(
                        "+----------------------------------------------------------------------------------------------+");
                System.out.println("\n" + GREEN + "  [OK] Summary report saved to 'report.txt'." + RESET);
            } catch (IOException e) {
                System.out.println("\n" + RED + "  [!] Error: Could not save report.txt: " + e.getMessage() + RESET);
            }
        }
    }

    public void saveToFile() {
        try (PrintWriter writer = new PrintWriter(new FileWriter(fileName))) {
            writer.println("StudentID|Name|RoomNo|RoomCapacity|ApplianceType|ApplianceBrand|ApplianceQty|TotalFee");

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
                    .println("\n" + GREEN + "  [OK] " + residentCount + " resident records saved to " + fileName + " successfully." + RESET);
        } catch (IOException e) {
            System.out.println("\n" + RED + "  [!] Error saving to file: " + e.getMessage() + RESET);
        }
    }

    public void loadFromFile() {
        File file = new File(fileName);
        if (!file.exists()) {
            System.out.println("\n" + RED + "  [!] No existing " + fileName + " resident records found. Starting fresh." + RESET);
            return;
        }

        residentCount = 0; // Reset count before loading
        try (BufferedReader reader = new BufferedReader(new FileReader(file))) {
            String line;
            while ((line = reader.readLine()) != null && residentCount < MAX) {
                line = line.trim();
                if (line.isEmpty())
                    continue; // Skip empty lines

                if (line.startsWith("StudentID|"))
                    continue; // Skip header row

                String[] parts = line.split("\\|");
                if (parts.length == 8) {
                    String id = parts[0];
                    String name = parts[1];
                    String roomNo = parts[2];
                    int capacity = Integer.parseInt(parts[3]);
                    String appType = parts[4];
                    String appBrand = parts[5];
                    int appQty = Integer.parseInt(parts[6]);

                    // Standardise room no from older records
                    if (formatRoomNo(roomNo) != null)
                        roomNo = formatRoomNo(roomNo);
                    // Warn about records saved before the room limit existed
                    if ((capacity == 3 || capacity == 4) && !canJoinRoom(roomNo, capacity, -1))
                        System.out.println("  Please update or delete the record of " + id + ".");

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
            System.out.println("\n" + GREEN + "  [OK] Loaded " + residentCount + " resident record(s) from " + fileName + "." + RESET);
        } catch (IOException | NumberFormatException e) {
            System.out.println("\n" + RED + "  [!] Error loading from file: " + e.getMessage() + RESET);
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
                System.out.println("\n" + RED + "  [!] Invalid input! Please enter a number between 1 and 6." + RESET);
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
                    system.deleteResident();
                    break;
                case 5:
                    system.generateReport();
                    break;
                case 6:
                    system.saveToFile();
                    System.out.println("\n  Thank you for using KolejCare. Goodbye!\n");
                    break;
                default:
                    System.out.println("\n" + RED + "  [!] Invalid choice. Please enter a number between 1 and 6." + RESET);
            }
        } while (choice != 6);
    } // closes main()
} // closes HostelSystem class