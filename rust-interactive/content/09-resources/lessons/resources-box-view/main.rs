fn main(){
    let owned:Result<Box<i32>,String>=Ok(Box::new(7));
    let view:Result<&i32,&String>=owned.as_deref();
    println!("view={view:?}");
    println!("owned={owned:?}");
}
