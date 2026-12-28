package KolejCare_Java;

public class TripleRoomResident extends HostelResident{
    private static final double APPLIANCE_FEE = 10.00;
    private double baseRoomFee;

    public TripleRoomResident(){
        super();
        setRoomCapacity(3);
        baseRoomFee = 315.00;
    }

    public TripleRoomResident(String id, String nm, String rn, int rc, String appT, String appB, int appQ){
        super(id, nm, rn, rc, appT, appB, appQ);
        baseRoomFee = 315.00;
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
        return "3 Person Room";
    }
}