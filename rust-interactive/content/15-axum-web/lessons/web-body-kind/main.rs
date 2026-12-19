use axum::{Router, body::{Body, Bytes, to_bytes}, http::{Request, StatusCode}, routing::post};
use tower::ServiceExt;
async fn text(body: String) -> (StatusCode, String) { (StatusCode::CREATED, body) }
async fn raw(body: Bytes) -> String { format!("raw:{}", body.len()) }
#[tokio::main(flavor = "current_thread")]
async fn main(){
 let app = Router::new().route("/text",post(text)).route("/raw",post(raw));
 for (path,mime,bytes) in [("/text",None,b"ok".as_slice()),("/text",Some("application/octet-stream"),b"ok".as_slice()),("/text",None,b"\xff".as_slice()),("/raw",None,b"\xff".as_slice())]{
  let mut request=Request::post(path);if let Some(mime)=mime{request=request.header("content-type",mime);}
  let response=app.clone().oneshot(request.body(Body::from(bytes)).unwrap()).await.unwrap();
  let status=response.status().as_u16();
  if response.status().is_success(){let bytes = to_bytes(response.into_body(), 1024).await.unwrap();println!("{path} {mime:?} {status} {}",std::str::from_utf8(&bytes).unwrap());}
  else{println!("{path} {mime:?} {status}");}
 }
}
