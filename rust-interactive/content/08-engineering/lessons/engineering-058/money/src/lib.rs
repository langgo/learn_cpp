pub struct Money(u32);
impl Money { pub fn new(cents:u32)->Self{Self(cents)} pub fn cents(&self)->u32{self.0} }
