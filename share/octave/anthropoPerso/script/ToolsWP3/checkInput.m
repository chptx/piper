function [errorCode]=checkInput(Input)
%
% Check on supported values of inputs the anthropometric
%      tools
%
if isfield(Input,'AnthropometricDataset')
    if ~strcmp(Input.AnthropometricDataset,'ANSUR') &&...
            ~strcmp(Input.AnthropometricDataset,'SNYDER') &&...
                  ~strcmp(Input.AnthropometricDataset,'CCTANTHRO')
        error('Only the ANSUR, SNYDER or CCTANTHRO datasets are currently supported')
    end
    %    
end
%
if isfield(Input,'SampleOutputType')
    for j=1:length(Input.SampleOutputType)
        if ~strcmp(Input.SampleOutputType{j},'MeanOnly')...
                && ~strcmp(Input.SampleOutputType{j},'SampledOutput')
            error('Check SampleOutputType value')
        end
    end
end
%
if isfield(Input,'SampleInputType')
    for j=1:length(Input.SampleInputType)
        if ~strcmp(Input.SampleInputType{j},'FixedPredictor')...
                && ~strcmp(Input.SampleInputType{j},'SampledPredictor')
            error('Check SampleInputType value')
        end
    end
end
%
if isfield(Input,'SampleInputPDFType')
    if ~strcmp(Input.SampleInputPDFType,'Normal')
        error('Check supported value of SampleInputPDFType')
    end
end
%
if isfield(Input,'SampleOutputPDFType')
    if ~strcmp(Input.SampleOutputPDFType,'Normal')
        error('Check supported value of SampleOutputPDFType')
    end
end
%
if isfield(Input,'Population')
    if ~isfield(Input.Population,'NBins') || ~isfield(Input.Population,'Bin')
        error('The population descriptors are not complete')
    end
    %
    if Input.Population.NBins ~= length(Input.Population.Bin)
        error('The bins are not all described')
    end
    %
end
