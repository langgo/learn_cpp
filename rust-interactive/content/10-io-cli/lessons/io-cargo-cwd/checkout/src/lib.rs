#[test]
fn relative_report_is_read_from_member_root(){
    assert_eq!(std::fs::read_to_string("report.txt").unwrap(),"checkout report\n");
}
