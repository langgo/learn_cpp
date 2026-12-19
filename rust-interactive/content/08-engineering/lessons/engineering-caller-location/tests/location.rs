use lesson::rejection_site;

#[test]
fn reports_call_site_in_external_crate() {
    let expected = line!() + 1;
    let site = rejection_site();
    assert!(site.file().ends_with("tests/location.rs"), "{site}");
    assert_eq!(site.line(), expected);
}
