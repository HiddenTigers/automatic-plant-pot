$(document).ready(function() {

  $("main#spapp > section").height($(document).height() - 60);

  var app = $.spapp({pageNotFound : 'error_404'}); // initialize


  function switchOnLight(lightStatus)
  {
    $.ajax({
      type: "POST",
      url: window.localStorage.getItem("bdomain").concat("/api/setLight"),
      // The key needs to match your method's input parameter (case-sensitive).
      data: JSON.stringify({ "lightstatus": lightStatus }),
      contentType: "application/json; charset=utf-8",
      headers:{'API_key': window.localStorage.getItem("apikey")},
      dataType: "json",
      success: function(data){

      },
      error: function (xhr, ajaxOptions, thrownError) {
        //alert(xhr.status);
        console.log(thrownError);
    } 
  });
  setTimeout(()=> {
    if(lightStatus == false){
      $("#lighton").prop('disabled', false)
      $("#lightoff").prop('disabled', true)         
    }
    else
    {
      $("#lighton").prop('disabled', true)
      $("#lightoff").prop('disabled', false)              
    }
  },100);
  }

  function switchOnMotor(motorStatus)
  {
    $.ajax({
      type: "POST",
      url: window.localStorage.getItem("bdomain").concat("/api/setMotor"),
      // The key needs to match your method's input parameter (case-sensitive).
      data: JSON.stringify({ "motorstatus": motorStatus }),
      contentType: "application/json; charset=utf-8",
      headers:{'API_key': window.localStorage.getItem("apikey")},
      dataType: "json",
      success: function(data){

      },
      error: function (xhr, ajaxOptions, thrownError) {
        //alert(xhr.status);
        console.log(thrownError);
    } 
  });
  setTimeout(()=> {
    if(motorStatus == false){
      $("#motoron").prop('disabled', false)
      $("#motoroff").prop('disabled', true)        
    }
    else
    {
      $("#motoron").prop('disabled', true)
      $("#motoroff").prop('disabled', false)              
    }
  },100);
  }

  function updateParametersV2(){
  //alert(window.localStorage.getItem("bdomain").concat("/api/getFullState"));
  $.ajax({
    type:'GET',
    url : window.localStorage.getItem("bdomain").concat("/api/getFullState"),
    dataType:'json',
    headers:{'API_key': window.localStorage.getItem("apikey")},
    success: function (data) {            
      //console.log(data);
      $("#temperature").html(data.temperatureC)
      $("#soilmoisture").html(data.soilmoisture)  
      $("#lightintensity").html(data.lightint)
      $("#waterlevel").html(data.waterlevel)        
      let lightStatus = data.lightstatus;
      if(lightStatus == "0"){
        $("#lighton").prop('disabled', false)
        $("#lightoff").prop('disabled', true)        
      }
      else
      {
        $("#lighton").prop('disabled', true)
        $("#lightoff").prop('disabled', false)              
      }

      let motorstatus = data.motorstatus;
      if(motorstatus == "0"){
        $("#motoron").prop('disabled', false)
        $("#motoroff").prop('disabled', true)
      }
      else
      {
        $("#motoron").prop('disabled', true)
        $("#motoroff").prop('disabled', false)    
      }   
      
      let autowater = data.autowater;
      if(autowater == "1")
      {
        $("#motorCard").hide();
      }
      else{
        $("#motorCard").show();
      }


    },
    error: function (xhr, ajaxOptions, thrownError) {
        //alert(xhr.status);
        console.log(thrownError);
    } 
  }); 
  }
  function controlFromInput(fromSlider, fromInput, toInput, controlSlider) {
    const [from, to] = getParsed(fromInput, toInput);
    fillSlider(fromInput, toInput, '#C6C6C6', '#25daa5', controlSlider);
    if (from > to-5) {
        fromSlider.value = to-5;
        fromInput.value = to-5;
    } else {
        fromSlider.value = from;
        fromInput.value = from;
    }
    
}
    
function controlToInput(toSlider, fromInput, toInput, controlSlider) {
    const [from, to] = getParsed(fromInput, toInput);
    fillSlider(fromInput, toInput, '#C6C6C6', '#25daa5', controlSlider);
    setToggleAccessible(toInput);
    if (from+5 <= to) {
        toSlider.value = to;
        toInput.value = to;
    } else {
        toInput.value = from+5;
        toSlider.value = from+5;
    }
    
}

function controlFromSlider(fromSlider, toSlider, fromInput) {
  
  const [from, to] = getParsed(fromSlider, toSlider);
  //console.log(from);
  fillSlider(fromSlider, toSlider, '#C6C6C6', '#25daa5', toSlider);
  if (from > to-5) {
      fromInput.value = to-5;
      fromSlider.value = to-5;
  } else {
      fromInput.value = from;
      fromSlider.value = from;
  }
}

function controlToSlider(fromSlider, toSlider, toInput) {
  
  const [from, to] = getParsed(fromSlider, toSlider);
  //console.log(to);
  fillSlider(fromSlider, toSlider, '#C6C6C6', '#25daa5', toSlider);
  setToggleAccessible(toSlider);
  if (from +5 <= to) {
      toInput.value = to;
      toSlider.value = to;
  } else {
      toInput.value = from+5;
      toSlider.value = from+5;
  }
}


function getParsed(currentFrom, currentTo) {
  const from = parseInt(currentFrom.value, 10);
  const to = parseInt(currentTo.value, 10);
  return [from, to];
}

function fillSlider(from, to, sliderColor, rangeColor, controlSlider) {
  const rangeDistance = 100; // Assuming your range is from 0 to 100
  const fromPosition = (from.value / rangeDistance) * 100;
  const toPosition = (to.value / rangeDistance) * 100;

  controlSlider.style.background = `linear-gradient(
    to right,
    ${sliderColor} 0%,
    ${sliderColor} ${fromPosition}%,
    ${rangeColor} ${fromPosition}%,
    ${rangeColor} ${toPosition}%, 
    ${sliderColor} ${toPosition}%, 
    ${sliderColor} 100%)`;
}

function setToggleAccessible(currentTarget) {
  const toSlider = document.querySelector('#toSlider');
  if (Number(currentTarget.value) <= 0 ) {
    toSlider.style.zIndex = 2;
  } else {
    toSlider.style.zIndex = 0;
  }
}

  // define routes
  app.route({
    view: 'view_1',
    onCreate: function() { 
      //$("#view_1").append($.now()+': Written on create<br/>'); 
    },
    onReady: function() { 

        $("#submitSettings").click(function() {
          window.localStorage.setItem("bdomain", $("#bdomain").val());
          window.localStorage.setItem("apikey", $("#apikey").val());
          $("#savedSettings").show();
          setTimeout(() => {
            $("#savedSettings").hide();
          }, 2000);
        });

        $("#bdomain").val(window.localStorage.getItem("bdomain"));
        $("#apikey").val(window.localStorage.getItem("apikey"));  
        
       // $("#view_1").append($.now()+': Written when ready<br/>'); 
      }
  });
  app.route({view: 'view_2', 
            load: 'view_2.html' ,
            onReady : function() {
              updateParametersV2();
               setInterval(function () {
                updateParametersV2();
              }, 8000);
              $("#lighton").click(function() {
                switchOnLight(true);
              });
              $("#lightoff").click(function() {
                switchOnLight(false);
              });  
 
              $("#motoron").click(function() {
                switchOnMotor(true);
              });
              $("#motoroff").click(function() {
                switchOnMotor(false);
              });               
            }
  });

  function checkValue(toSlider, fromInput, toInput, controlSlider)
{
  const [fromi, toi] = getParsed(fromInput, toInput);
  if (toi>100){
    toInput.value = 100;
    $("#toohighval").fadeIn("slow");
    setTimeout(function(){
      $("#toohighval").fadeOut("slow");
  }, 2000)
}
else if (toi<0){
    toInput.value = 0;
    $("#toolowval").fadeIn("slow");
    setTimeout(function(){
      $("#toolowval").fadeOut("slow");
  }, 2000)
}
if (fromi<0){
  fromInput.value = 0;
  $("#toolowval").fadeIn("slow");
  setTimeout(function(){
    $("#toolowval").fadeOut("slow");
}, 2000)
}
else if (fromi>100){
  toInput.value = 100;
  $("#toohighval").fadeIn("slow");
  $("#toohighval").fadeIn("slow");
  setTimeout(function(){
    $("#toohighval").fadeOut("slow");
}, 2000)
}
const [fromi2, toi2] = getParsed(fromInput, toInput);
console.log("before: " + fromi2)
console.log("before: " + toi2)



}

function sendValues(toSlider, fromInput, toInput, controlSlider)
{
const [fromi2, toi2] = getParsed(fromInput, toInput);
console.log("before: " + fromi2);
console.log("before: " + toi2);

var autow;

var isChecked=document.getElementById("myCheck").checked;
console.log(isChecked);

//console.log(document.getElementById("myCheck").value);
if (isChecked == true){
  autow = "1";
}
else{
  autow = "0";
}

$.ajax({
  type: "POST",
  url: window.localStorage.getItem("bdomain").concat("/api/setThresholds"),
  // The key needs to match your method's input parameter (case-sensitive).
  data: JSON.stringify({ "highval": toi2, "lowval": fromi2,"autowater":  autow}),
  contentType: "application/json; charset=utf-8",
  headers:{'API_key': window.localStorage.getItem("apikey")},
  dataType: "json",
  success: function(data){
    $("#savedthresholds").fadeIn("slow");
    setTimeout(function(){
      $("#savedthresholds").fadeOut("slow");
  }, 2000)
  },
  error: function (xhr, ajaxOptions, thrownError) {
    //alert(xhr.status);
    //console.log(thrownError);
} 
});

$("#savedthresholds").fadeIn("slow");
    setTimeout(function(){
      $("#savedthresholds").fadeOut("slow");
  }, 2000)


}

function updateThresholds(){
  //alert(window.localStorage.getItem("bdomain").concat("/api/getFullState"));
  $.ajax({
    type:'GET',
    url : window.localStorage.getItem("bdomain").concat("/api/getThresholds"),
    dataType:'json',
    headers:{'API_key': window.localStorage.getItem("apikey")},
    success: function (data) {            
        
      let highVal = data.highvalue;
      let lowVal = data.lowvalue;
      let autoWater = data.autowater;


      $("#fromInput").val(lowVal);
      $("#fromSlider").val(lowVal);
      $("#fromInput").trigger('input');
      $("#fromSlider").trigger('input');


      $("#toInput").val(highVal);
      $("#toSlider").val(highVal);

      $("#toInput").trigger('input');
      $("#toSlider").trigger('input');
      if(autoWater =="1"){
        $('#myCheck').prop('checked', true);
      }
      else{
        $('#myCheck').prop('checked', false);
      }
      

    },
    error: function (xhr, ajaxOptions, thrownError) {
        //alert(xhr.status);
        console.log(thrownError);
    } 
  }); 
  }
  
  
  
  app.route({
    view: 'view_3', 
    load: 'view_3.html' ,
    onCreate: function() { 
      //$("#view_3").append("I'm the third view"); 
    },
    onReady : function() {
     
      const fromSlider = document.querySelector('#fromSlider');
      const toSlider = document.querySelector('#toSlider');
      const fromInput = document.querySelector('#fromInput');
      const toInput = document.querySelector('#toInput');
      fillSlider(fromSlider, toSlider, '#C6C6C6', '#25daa5', toSlider);
      setToggleAccessible(toSlider);
      
      fromSlider.oninput = () => controlFromSlider(fromSlider, toSlider, fromInput);
      toSlider.oninput = () => controlToSlider(fromSlider, toSlider, toInput);
      fromInput.oninput = () => controlFromInput(fromSlider, fromInput, toInput, toSlider); 
      toInput.oninput = () => controlToInput(toSlider, fromInput, toInput, toSlider);

      fromSlider.onchange = () => checkValue(fromSlider, fromInput, toInput, toSlider);
      toSlider.onchange = () => checkValue(fromSlider, fromInput, toInput, toSlider);
      fromInput.onchange = () => checkValue(fromSlider, fromInput, toInput, toSlider);
      toInput.onchange = () => checkValue(fromSlider, fromInput, toInput, toSlider);

      setTimeout(() => {
        updateThresholds();
      }, 10);
      

      $("#submitthresholds").click(function() {
        sendValues(fromSlider, fromInput, toInput, toSlider);
      });

      
    }  
  });

  // run app
  app.run();

});