package KolejCare_Java;

public class QuadRoomResident extends HostelResident{
    private static final double APPLIANCE_FEE = 10.00;
    private double baseRoomFee;

    public QuadRoomResident(){
        super();
        setRoomCapacity(4);
        baseRoomFee = 210.00;
    }

    public QuadRoomResident(String id, String nm, String rn, int rc, String appT, String appB, int appQ){
        super(id, nm, rn, rc, appT, appB, appQ);
        baseRoomFee = 210.00;
    }

    public void setBaseRoomFee(double br){
        baseRoomFee = br;
    }

    public double getBaseRoomFee(){
        return baseRoomFee;
    }

    public double calculateHostelFee(){
        return baseRoomFee + (getApplianceQty() * APPLIANCE_FEE);
    }

    public String getRoomCategory(){
        return "4-Person Room";
    }
}
