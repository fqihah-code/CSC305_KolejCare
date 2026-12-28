package KolejCare_Java;

public abstract class HostelResident {
    private String studentID;
    private String name;
    private String roomNo;
    private int roomCapacity;
    private String applianceType;
    private String applianceBrand;
    private int applianceQty;

    public HostelResident(){
        studentID = "";
        name = "";
        roomNo = "";
        roomCapacity = 0;
        applianceType = "None";
        applianceBrand = "None";
        applianceQty = 0;
    }

    public HostelResident(String id, String nm, String rn, int rc, String appT, String appB, int appQ){
        studentID = id;
        name = nm;
        roomNo = rn;
        roomCapacity = rc;
        applianceType = appT;
        applianceBrand = appB;
        applianceQty = appQ;
    }

    public void setStudentID(String id){
        studentID = id;
    }
    public void setName(String nm){
        name = nm;
    }
    public void setRoomNo(String rn){
        roomNo = rn;
    }
    public void setRoomCapacity(int rc){
        roomCapacity = rc;
    }
    public void setApplianceType(String appT){
        applianceType  = appT;
    }
    public void setApplianceBrand(String appB){
        applianceBrand = appB;
    }
    public void setApplianceQty(int appQ){
        applianceQty = appQ;
    }

    public String getStudentID(){
        return studentID;
    }
    public String getName(){
        return name;
    }
    public String getRoomNo(){
        return roomNo;
    }
    public int getRoomCapacity(){
        return roomCapacity;
    }
    public String getApplianceType(){
        return applianceType;
    }
    public String getApplianceBrand(){
        return applianceBrand;
    }
    public int getApplianceQty(){
        return applianceQty;
    }

    public abstract double calculateHostelFee();
    public abstract String getRoomCategory();

    //display for search / record views
    public String toString(){
        return String.format(
            "  %-22s : %s%n" +
            "  %-22s : %s%n" +
            "  %-22s : %s (%s)%n" +
            "  %-22s : %s (%s) x %d%n" +
            "  %-22s : RM %7.2f",
            "Student ID", studentID,
            "Full Name", name,
            "Room Allocation", roomNo, getRoomCategory(),
            "Electrical Appliance", applianceType, applianceBrand, applianceQty,
            "TOTAL SEMESTER FEE", calculateHostelFee()
        );
    }
}