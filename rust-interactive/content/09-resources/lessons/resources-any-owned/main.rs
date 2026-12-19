use std::any::Any;
fn main(){
    let value:Box<dyn Any>=Box::new(42_i32);
    let value=value.downcast::<String>().expect_err("not String");
    println!("returned_i32={}",value.is::<i32>());
    let number=value.downcast::<i32>().expect("i32");
    println!("owned={}",*number);
}
