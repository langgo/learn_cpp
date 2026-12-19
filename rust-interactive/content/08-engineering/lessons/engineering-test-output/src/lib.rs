pub fn double(value:i32)->i32{value*2}
#[test]
fn checks_double(){assert_eq!(double(3),6);println!("summary_value={}",double(3));}
