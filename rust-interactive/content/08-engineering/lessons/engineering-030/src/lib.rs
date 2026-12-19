pub fn double(value:i32)->i32{value*2}
#[test]
fn checks_double(){let note=String::from("{北} 检查");assert_eq!(double(3),6,"{note}");}
