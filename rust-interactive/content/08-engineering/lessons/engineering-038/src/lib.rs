#[test]
fn parses_integer() -> Result<(), std::num::ParseIntError> {
    let value: i32 = "12".parse()?;
    assert_eq!(value, 12);
    Ok(())
}
