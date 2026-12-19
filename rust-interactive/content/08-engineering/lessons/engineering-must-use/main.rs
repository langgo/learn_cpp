#[must_use]
fn prepared()->u32{3}
fn forwarded()->u32{prepared()}
fn main(){let _ = forwarded as fn()->u32; forwarded();println!("continued");}
