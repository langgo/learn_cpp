pub fn require_positive(value:i32){assert!(value>0,"positive required");}
#[test]
#[should_panic(expected="positive required")]
fn rejects_zero(){require_positive(0);}
